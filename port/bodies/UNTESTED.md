# Hand bodies not proven by `agent.py test` (reviewed line by line against the asm instead)

| addr | function | why the tester can't confirm it |
|---|---|---|
| 3047d0 | CVehicleSpecification::FillVisitLists | same-file callee FillVisitList is inlined on the PC; the tester expects a call |
| 3023e0 | CVehicleSpecification::GetRestHeight | same-file callee GetRestSuspensionCompression inlined; PS2 side mocks it |
| 2d5d08 | CBikeHandling::GetOrientation | every random trial crashed on the PS2 side (nothing compared) |
| 2dadb8 | CCarHandling::GetOrientation | every random trial crashed on the PS2 side (nothing compared) |
| 2ea4e8 | nDrawVehicleHierarchy::GetWheelTransform | m_pHMParts is always null in the random world: positive m_MovingPartRef -> PS2 low-memory skip, negative -> PS2 reads 0xffffxxxx unflagged while the PC segfaults (tester gap). VU0 program 4 (vu0_micro_sincos2) checked bit-exact vs the VU0 emulator (then tools/vu0.py, now tools/difftest-rs/src/vu0.rs) on 20k inputs |
| 2e6978 | CVehicle::SendVehicleMessage | `test --func`: every trial passes except (a) eMsgGet/ApplyDamageStateDigest: the msg object is a 4-byte sVehicleMessage on the native side, the mocked digest call overruns it (heap corruption / crash), and (b) same-file callees (Get*IfNecessary, Release*): mocked on the PS2 side with --func but run for real natively. Whole-file test does not build: thunks.cpp calls the two local-class Draw helpers (0x2ecff0, 0x2ed160) with no arguments (tester bug) |
| 2ea828 | CVehicle::DrawVehicleHierarchyLite | PS2 crashes on every trial (m_piHandling is null in the random world: vtable read at 0x2ea9b8). Scratchpad batch/ghost buffers (0x70000000/0x70001270) are locals on the PC |
| 2eb750 | CVehicle::DrawVehicleHierarchy | PS2 crashes on every trial (m_pMPVL is null in the random world: read at 0x2eb9a0). Scratchpad matrices/batch/ghosts (0x70000000..) are locals; nTransformIndex = index into the local matrix array |
| 2ed3b0 | CVehicle::Draw | PS2 crashes on every trial (m_piQueryHandling / singleton[0x25] null in the random world: 0x2ed484/0x2ed488). vcallms 0x530 -> vu0_cos; uninitialised pos2/colour2 of the 1-light siren flare passed as zero |
| 2e5190 | cDamageSection::DSstatechange | PS2 crashes on every trial (pOwner / m_piHandling null in the random world: 0x2e51d4/0x2e51ec). vcallms 0x478/0x530 -> vu0_sin/vu0_cos; phObjectPostCollisionCallBackDataSet takes the callback-handle address as a 32-bit int |
| 2ff028 | CIVehicleManager::GetVehicleLighting | passes except when lighting is required: Illuminate's out-param is a stack local whose address the tester cannot map between PS2 and PC (tester gap) |
| 3d8540 | CVehicleManager::FeedTheVultures | 1/100 trials: random m_vVultures.m_size = 100 > capacity 64; the PS2 overrun stays inside the 0x854-byte manager (12-byte elements), the PC one (24-byte elements) leaves it (garbage input) |
| 2fc3f0 | CVehicleManager::CreateUninitialisedVehicle | PS2 crashes on every trial (singleton[0xc1] null in the random world: 0x2fc420) |
| 2fcec0 2fd0e0 2fd300 2fca90 | CVehicleManager::GetMovingPartHolder / GetAnimatingPanelManager / GetMutableCollisionShape / GetDamageSectionHolder | PS2 crashes on every trial (piApplicant null in the random world) |
| 2fbf88 | CVehicleManager::CreateVehicle(void*, type) | PS2 crashes on every trial (pData null). PARTIAL: the PS2 destroys factory objects through vtable slot 1 before releasing their buffer; dpl.h has no virtual destructor for IHandlingInternal/IVehicle, so only the buffer release is ported (TODO in the body) |
| 2fb940 | CVehicleManager::CreateVehicle(type, pos, ...) | --func: the PS2 mocks same-file CreateUninitialisedVehicle, the native build runs it for real on a null singleton (crash). Same PARTIAL destructor note as 2fbf88 |

Held back (not merged): 3044d8 CVehicleSpecification::GetCosmeticInfo, its port crashed in 11-16% of trials.

## InCarStateMachine.cpp hand bodies (2026-12-07), reviewed against the asm, not proven by `agent.py test`
| addr | function | why |
|---|---|---|
| 242ed8 | InCarStateMachine::ExitVehicle | PS2 side crashes on 400/400 random inputs (needs a real CCharacter); the decision flags were rebuilt from the asm; `cancel` starts as 0x3f80000000000000 like the PS2 register |
| 245cf8 / 245fb8 / 2462e8 | PlayBindPoseAnim / PlayFullBodyAnimAtAlpha / PlayOverlayAnim | mock returning a non-trivial class by value |
| 23cdd0 | Die | same |
| 242128 | SeatVacant | PS2 side crashes on every trial |
| 241bc0 | ExitVehicleGetDoor | PS2 side crashes on every trial |
| 23a720 | Initialise | PS2 side crashes on every trial |
| 23d180 | HandleEvents | same-file callee SmashWindow is inlined on the PC; the tester expects a call |
| 247818 / 244318 | SetOverlayShuntMode / BreatheMode | run the hand-written PlayOverlayAnim for real while the PS2 side mocks it |
| 244d60 / 245090 | GetClipTimeFromDirection / FromTarget | PS2 NaN vs port inf on random tables (division by zero), otherwise PASS |
| 245a28 / 2448b0 | AimWeaponMode / ShootWeapon | only the address of an embedded member differs (PS2 offset vs native) |

23ea40 ExitVehicleCheck is NOT in this list: written from Ghidra + asm (vcallms cos compares, vf0.w = 1) and PASSES difftest on 1,153 trials (447 skipped, PS2 null-pointer crashes). Requires the phCylinderCollisionWithWorld 9-argument overload and OBobject* phObjectGetMultiBase added to the generator (tools/gen_port_headers.py).
