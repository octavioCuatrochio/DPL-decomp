// STATUS: PORTED (retest 2026-12-11 RESULT OK after tester one-float-struct FP argument fix)
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Input/detail/Input_impl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Input/detail/Input_impl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2bf368 detail::get_current_value
__attribute__((noinline)) float detail__get_current_value(struct Input__130_10035 data) {
	// locals in the PS2 build (incl. inlined callees):
	// float value;
  float fVar1;
  float fVar2;
  uint8 uStack_1e;
  uint8 uStack_1d;
  
                    /* end of inlined section */
  uStack_1e = data.type;
  uStack_1d = data.direction;
  if (uStack_1e == '\0') {
    fVar1 = ((CGamepad *)(_7hamster_g_aSingletons[0x20]))->CGamepad::GetStickF(GAMEPAD1, (GAMEPAD_STICK)((uint)(ushort)data.enum_value))
    ;
    if ((((uStack_1d == '\0') || (fVar2 = fVar1, fVar1 <= 0.0f)) && (fVar2 = 0.0f, uStack_1d == '\0')) && (fVar1 < 0.0f)) {
      fVar2 = -fVar1;
    }
  }
  else {
    fVar1 = ((CGamepad *)(_7hamster_g_aSingletons[0x20]))->CGamepad::GetButtonF(GAMEPAD1, (GAMEPAD_BUTTON)((uint)(ushort)data.enum_value));
    if (uStack_1d == '\0') {
      fVar2 = fVar1;
    }
    else {
      fVar2 = 0.0f;
      if (fVar1 == 0.0f) {
        fVar2 = 1.0f;
      }
    }
  }
  return fVar2;
}

// 0x2bfa70 detail::SkipAction
void detail__SkipAction(union DataUnion *&datum, union DataUnion *check) {
	// PS2 asm: is_signed (byte 0 of the action) == 0 -> unsigned skip, else signed skip; functor is 0
	if ((datum->a).is_signed == 0) {
		detail__skip_unsigned_input_detail__process_unsigned_action_detail__skip_unsigned_input_(datum, check, skip_unsigned_input{});
	} else {
		detail__skip_signed_action_detail__process_signed_action_detail__skip_signed_action_(datum, check, skip_signed_action{});
	}
}

// 0x2bfab0 Input_impl::Input_impl
Input_impl::Input_impl(union DataUnion *&datum, union DataUnion *check) {
	float v;
	if ((datum->a).is_signed != 0) {
		v = detail__read_signed_action_detail__process_signed_action_detail__read_signed_action_(datum, check, read_signed_action{0.0f}).value;
	} else {
		v = detail__read_unsigned_input_detail__process_unsigned_action_detail__read_unsigned_input_(datum, check, read_unsigned_input{1.0f}).value;
	}
	this->value_ = v;
	this->debounce_ = (v != 0.0f);

}

// 0x2bfb30 Input_impl::Update
void Input_impl::Update(union DataUnion *&datum, union DataUnion *check) {
	float v;
	if ((datum->a).is_signed != 0) {
		v = detail__read_signed_action_detail__process_signed_action_detail__read_signed_action_(datum, check, read_signed_action{0.0f}).value;
	} else {
		v = detail__read_unsigned_input_detail__process_unsigned_action_detail__read_unsigned_input_(datum, check, read_unsigned_input{1.0f}).value;
	}
	this->value_ = v;
	if (this->debounce_ && v == 0.0f) {
		this->debounce_ = false;
	}

}

// 0x2bfbb0 Input_impl::Reconnect
void Input_impl::Reconnect(union DataUnion *&datum, union DataUnion *check) {
	float v;
	if ((datum->a).is_signed != 0) {
		v = detail__read_signed_action_detail__process_signed_action_detail__read_signed_action_(datum, check, read_signed_action{0.0f}).value;
	} else {
		v = detail__read_unsigned_input_detail__process_unsigned_action_detail__read_unsigned_input_(datum, check, read_unsigned_input{1.0f}).value;
	}
	if (v != 0.0f) {
		this->debounce_ = true;
	}

}

// 0x2bfc30 Input_impl::IsPressed
bool Input_impl::IsPressed() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->debounce_ == false) && (bVar1 = true, this->value_ == 0.0f)) {
    bVar1 = false;
  }
  return bVar1;
}

// 0x3ca3c8 detail::read_signed_action detail::process_signed_action<detail::read_signed_action>
struct read_signed_action detail__read_signed_action_detail__process_signed_action_detail__read_signed_action_(union DataUnion *&datum, union DataUnion *check, struct read_signed_action f) {
  DataUnion *pDVar1;
  Input__130_10035 data;
  
  pDVar1 = datum;
  datum = pDVar1 + 3;
  // PS2 asm: the value of the 3rd unit minus the value of the 2nd unit (the functor f is not read)
  float fFirst = detail__get_current_value(pDVar1[2].i);
  float fSecond = detail__get_current_value(pDVar1[1].i);
  struct read_signed_action result{};
  result.value = fFirst - fSecond;
  return result;
}

// 0x3ca450 detail::read_unsigned_input detail::process_unsigned_action<detail::read_unsigned_input>
struct read_unsigned_input detail__read_unsigned_input_detail__process_unsigned_action_detail__read_unsigned_input_(union DataUnion *&datum, union DataUnion *check, struct read_unsigned_input f) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int inputs;
	// float &__a;
	// PS2 asm: starts from f.value; each of the n following units gives v = get_current_value(unit),
	// and the running value becomes v when v < running (c.olt.s), else stays. datum ends after the n units.
	float fValue = f.value;
	DataUnion *pDVar1 = datum;
	unsigned int inputs = (unsigned int)(pDVar1->a).number_of_inputs;
	datum = pDVar1 + 1;
	while (inputs != 0) {
		DataUnion *pUnit = datum;
		datum = pUnit + 1;
		float fInput = detail__get_current_value(pUnit->i);
		if (fInput < fValue) {
			fValue = fInput;
		}
		inputs = inputs - 1;
	}
	struct read_unsigned_input result{};
	result.value = fValue;
	return result;
}

// 0x3ca508 detail::skip_signed_action detail::process_signed_action<detail::skip_signed_action>
struct skip_signed_action detail__skip_signed_action_detail__process_signed_action_detail__skip_signed_action_(union DataUnion *&datum, union DataUnion *check, struct skip_signed_action f) {
  datum = datum + 3;
  return f;
}

// 0x3ca520 detail::skip_unsigned_input detail::process_unsigned_action<detail::skip_unsigned_input>
struct skip_unsigned_input detail__skip_unsigned_input_detail__process_unsigned_action_detail__skip_unsigned_input_(union DataUnion *&datum, union DataUnion *check, struct skip_unsigned_input f) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int inputs;
  uint inputs;
  DataUnion *pDVar2;
  
  inputs = (uint)(datum->a).number_of_inputs;
  pDVar2 = datum + 1;
  datum = pDVar2 + inputs;
  return f;
}

