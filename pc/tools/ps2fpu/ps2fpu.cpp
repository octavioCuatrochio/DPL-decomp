// ps2fpu: clang pass plugin for the game sources (src/): the EE FPU's division and square root round to nearest.
//
// The PC runs the game with MXCSR in round-toward-zero (pc/include/pc_fpmode.h), the PS2's add.s / sub.s / mul.s
// (and the VU's ops). But the EE's div.s and sqrt.s round to nearest: the reference, PCSX2, runs DIV_S under
// FPUDivFPCR (default Nearest) and SQRT_S forced to Nearest (pcsx2/x86/iFPU.cpp), and that is what made the
// time frames of CLoop::AddTimeFrame (1/hz * 2.94912e8, truncated) 19660800 there and 19660798 here.
//
// Every float fdiv and sqrt (llvm.sqrt / sqrtf, scalar or vector) becomes
//     q = (double)a / (double)b        (or sqrt((double)a)), under the current mode (toward zero: q truncated)
//     float(q rounded half-up to 24 bits on its bit pattern), unless q is Inf/NaN
// which is the correctly rounded-to-nearest float: the quotient or root of floats is never a float midpoint, and
// lies further than 2^-53 (relative) from one, so the truncated 53-bit q is on the same side of it. The bit
// rounding hides the pattern from InstCombine (fptrunc(fdiv(fpext, fpext)) would fold back to fdiv float), and
// needs no MXCSR switch. The double conversion back is exact, except past FLT_MAX (toward zero: FLT_MAX, the PS2
// clamp) and in the denormal range (flushed: FTZ, as the PS2).
//
// Except rsqrt: the EE's rsqrt.s (PCSX2: sqrtss then divss, the mode untouched) and VU0's vrsqrt (chopped like
// every VU op) are both ported as `a / sqrtf(b)`, and PS2 gcc emits rsqrt.s exactly when a square root feeds only
// a division. So a square root whose only use is as an fdiv divisor is an rsqrt: both stay as they are (truncated
// under the game's mode). mem2reg runs first, so `float s = sqrtf(x); q = 1.0f / s;` is seen as one too.
//
// Both take the root of |x|: the EE's sqrt.s / rsqrt.s ignore the sign (PCSX2 SQRT_S / RSQRT_S clear it, the
// emulator in tools/difftest-rs does sqrt(abs)), where sqrtf(-x) is NaN. So every float square root's operand
// becomes fabs(operand), rsqrt ones included (CLookAt::Step through MAq::construct gave NaN quaternions).
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/InstIterator.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/IntrinsicInst.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Plugins/PassPlugin.h"
#include "llvm/Transforms/Utils/Mem2Reg.h"

using namespace llvm;

namespace {

bool isFloatTy(Type *t) { return t->getScalarType()->isFloatTy(); }

bool isSqrt(Value *v) {
	auto *call = dyn_cast<CallInst>(v);
	if (!call || !isFloatTy(call->getType()) || call->arg_size() != 1) return false;
	if (auto *ii = dyn_cast<IntrinsicInst>(call)) return ii->getIntrinsicID() == Intrinsic::sqrt;
	Function *callee = call->getCalledFunction();
	return callee && (callee->getName() == "sqrtf" || callee->getName() == "__sqrtf_finite");
}

// the square root v (or the division by one) of an rsqrt: v's only use is as the divisor of an fdiv
bool isRsqrtSqrt(Value *v) {
	if (!isSqrt(v) || !v->hasOneUse()) return false;
	auto *div = dyn_cast<BinaryOperator>(*v->user_begin());
	return div && div->getOpcode() == Instruction::FDiv && div->getOperand(1) == v;
}

Type *withScalar(Type *t, Type *scalar) {
	if (auto *vt = dyn_cast<VectorType>(t)) return VectorType::get(scalar, vt->getElementCount());
	return scalar;
}

// q (double or <N x double>) rounded to nearest float, as described above
Value *roundToFloat(IRBuilder<> &b, Value *q, Type *floatTy) {
	Type *i64Ty = withScalar(q->getType(), b.getInt64Ty());
	Value *bits = b.CreateBitCast(q, i64Ty);
	Value *expo = b.CreateAnd(b.CreateLShr(bits, ConstantInt::get(i64Ty, 52)), ConstantInt::get(i64Ty, 0x7ff));
	Value *rounded = b.CreateAnd(b.CreateAdd(bits, ConstantInt::get(i64Ty, 1ull << 28)),
			ConstantInt::get(i64Ty, ~((1ull << 29) - 1)));
	Value *special = b.CreateICmpEQ(expo, ConstantInt::get(i64Ty, 0x7ff));
	Value *sel = b.CreateSelect(special, bits, rounded);
	return b.CreateFPTrunc(b.CreateBitCast(sel, q->getType()), floatTy);
}

struct Ps2FpuPass : PassInfoMixin<Ps2FpuPass> {
	PreservedAnalyses run(Function &f, FunctionAnalysisManager &) {
		SmallVector<Instruction *, 16> work;
		SmallVector<CallInst *, 16> roots;
		for (Instruction &inst : instructions(f)) {
			if (inst.getOpcode() == Instruction::FDiv && isFloatTy(inst.getType())) {
				if (!isRsqrtSqrt(inst.getOperand(1))) work.push_back(&inst);
			} else if (isSqrt(&inst)) {
				roots.push_back(cast<CallInst>(&inst));
				if (!isRsqrtSqrt(&inst)) work.push_back(&inst);
			}
		}
		for (CallInst *call : roots) {   // sqrt(|x|), as the EE (see the header)
			IRBuilder<> b(call);
			call->setArgOperand(0, b.CreateUnaryIntrinsic(Intrinsic::fabs, call->getArgOperand(0)));
		}
		for (Instruction *inst : work) {
			IRBuilder<> b(inst);
			Type *floatTy = inst->getType();
			Type *dblTy = withScalar(floatTy, b.getDoubleTy());
			Value *q;
			if (inst->getOpcode() == Instruction::FDiv) {
				q = b.CreateFDiv(b.CreateFPExt(inst->getOperand(0), dblTy), b.CreateFPExt(inst->getOperand(1), dblTy));
			} else {
				q = b.CreateUnaryIntrinsic(Intrinsic::sqrt, b.CreateFPExt(cast<CallInst>(inst)->getArgOperand(0), dblTy));
			}
			Value *r = roundToFloat(b, q, floatTy);
			inst->replaceAllUsesWith(r);
			inst->eraseFromParent();
		}
		return work.empty() ? PreservedAnalyses::all() : PreservedAnalyses::none();
	}
	static bool isRequired() { return true; }
};

}   // namespace

extern "C" LLVM_ATTRIBUTE_WEAK PassPluginLibraryInfo llvmGetPassPluginInfo() {
	return {LLVM_PLUGIN_API_VERSION, "ps2fpu", "1", [](PassBuilder &pb) {
		// at the start: before inlining and constant folding see a plain fdiv (folding it would round to nearest
		// anyway, but a folded multiply after it must not see through)
		pb.registerPipelineStartEPCallback([](ModulePassManager &mpm, OptimizationLevel) {
			FunctionPassManager fpm;
			fpm.addPass(PromotePass());
			fpm.addPass(Ps2FpuPass());
			mpm.addPass(createModuleToFunctionPassAdaptor(std::move(fpm)));
		});
	}};
}
