// STATUS: NOT STARTED

#ifndef PROJECTS_PHYSICS_DEV_PHYSICS_CODE_BROADPHASE_BPBROADPHASE_H
#define PROJECTS_PHYSICS_DEV_PHYSICS_CODE_BROADPHASE_BPBROADPHASE_H

BPBroadphase::InitialiseInPlace();
BPBroadphase::CreateRegion();
BPBroadphase::UpdateAllCollisionDecisions();
BPBroadphase::GetNextPairInternal();
BPBroadphase::LineInterceptCheck();
BPBroadphase::LineInterceptCheckMultiple();
BPBroadphase::GetNextSOCLPair();
BPBroadphase::AddStaticInteriorCollisions();
BPBroadphase::UpdateStaticCollisions();
BPBroadphase::AddStaticCollisionsWithLineCheck();
bpBroadPhaseCreate();
BPBroadphase::SizeOf();
BPBroadphase::Kill();
BPBroadphase::DeleteRegion();
BPBroadphase::RegisterModelList();
BPBroadphase::UnregisterModelList();
BPBroadphase::ResetStaticOverlaps();
BPBroadphase::SynchroniseDynamicCollisions();
BPBroadphase::GetFirstPair();
BPBroadphase::GetNextPair();
BPBroadphase::AddAdditionalOverlapPair();
BPBroadphase::RemoveFromAdditionalOverlaps();
BPBroadphase::GetSingleObjectCollisionList();
BPBroadphase::SingleObjectAndLineCheck();
BPBroadphase::GetFirstSOCLPair();
BPBroadphase::GetObjectB();
BPBroadphase::GetExportedInstanceObjectB();
BPBroadphase::GetCollisionModel();
BPBroadphase::GetRegion();
BPBroadphase::AddStaticCollisions();

#endif // PROJECTS_PHYSICS_DEV_PHYSICS_CODE_BROADPHASE_BPBROADPHASE_H
