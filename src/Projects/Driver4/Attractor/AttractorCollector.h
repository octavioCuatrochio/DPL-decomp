// STATUS: PORTED intended: PC sizes (remaining FAILs are only allocation sizes / raw bytes holding 8-byte pointers or vptrs; reviewed 2026-12-11)
// bucket: vecmath   PS2 file: Projects/Driver4/Attractor/AttractorCollector.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Attractor/AttractorCollector.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38eb00 attractor::ArrayInserter<SAttractorAntiParking>::~ArrayInserter
attractor__ArrayInserter_SAttractorAntiParking_::~attractor__ArrayInserter_SAttractorAntiParking_() {

  return;
}

// 0x38eb30 attractor::ArrayInserter<SAttractorParkedVehicle>::~ArrayInserter
attractor__ArrayInserter_SAttractorParkedVehicle_::~attractor__ArrayInserter_SAttractorParkedVehicle_() {

  return;
}

// 0x38f088 attractor::ArrayInserter<SAttractorParkedVehicle>::AddResult
void attractor__ArrayInserter_SAttractorParkedVehicle_::AddResult(struct attractor__Base &attractor, float unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
  if (this->m_num_elements != this->m_max_elements) {
    this->m_array[this->m_num_elements] = (SAttractorParkedVehicle *)(&attractor);
    this->m_num_elements = this->m_num_elements + 1;
  }
  return;
}

// 0x38f0b8 attractor::ArrayInserter<SAttractorAntiParking>::AddResult
void attractor__ArrayInserter_SAttractorAntiParking_::AddResult(struct attractor__Base &attractor, float unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
  if (this->m_num_elements != this->m_max_elements) {
    this->m_array[this->m_num_elements] = (SAttractorAntiParking *)(&attractor);
    this->m_num_elements = this->m_num_elements + 1;
  }
  return;
}

// 0x397038 attractor::ArrayInserter<SAttractorParkedPed>::~ArrayInserter
attractor__ArrayInserter_SAttractorParkedPed_::~attractor__ArrayInserter_SAttractorParkedPed_() {

  return;
}

// 0x3973c0 attractor::ArrayInserter<SAttractorParkedPed>::AddResult
void attractor__ArrayInserter_SAttractorParkedPed_::AddResult(struct attractor__Base &attractor, float unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
  if (this->m_num_elements != this->m_max_elements) {
    this->m_array[this->m_num_elements] = (SAttractorParkedPed *)(&attractor);
    this->m_num_elements = this->m_num_elements + 1;
  }
  return;
}

// 0x39d9d8 attractor::InserterNearestPred<SAttractorParkedVehicle>::operator()
bool attractor__InserterNearestPred_SAttractorParkedVehicle_::operator()(struct SAttractorParkedVehicle *&lhs, struct SAttractorParkedVehicle *&rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 diff1;
	// struct MAv4 diff2;
	// struct MAv4 &rhs;
	// MAreal result;
  float search_centre_x;
  float search_centre_x2;
  float search_centre_z;
  float search_centre_z2;
  MAv4 MVar5;
  
  MVar5 = ((attractor__Base *)(&lhs->m_base))->GetPosition();
  search_centre_x = AP_F4(MVar5.m_Vector)[0] - AP_F4((this->m_search_centre).m_Vector)[0];
  search_centre_z = AP_F4(MVar5.m_Vector)[2] - AP_F4((this->m_search_centre).m_Vector)[2];
  MVar5 = ((attractor__Base *)(&rhs->m_base))->GetPosition();
  search_centre_x2 = AP_F4(MVar5.m_Vector)[0] - AP_F4((this->m_search_centre).m_Vector)[0];
  search_centre_z2 = AP_F4(MVar5.m_Vector)[2] - AP_F4((this->m_search_centre).m_Vector)[2];
  return search_centre_x * search_centre_x + 0.0f + search_centre_z * search_centre_z < search_centre_x2 * search_centre_x2 + 0.0f + search_centre_z2 * search_centre_z2;
}

// 0x39e518 attractor::ArrayInserterNearest<SAttractorParkedVehicle>::AddResult
void attractor__ArrayInserterNearest_SAttractorParkedVehicle_::AddResult(struct attractor__Base &attractor, float distSq_2d) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
	// struct SAttractorParkedVehicle **__first;
	// struct SAttractorParkedVehicle **__last;
	// int __n;
	// int __k;
	// struct SAttractorParkedVehicle *&lhs;
	// float rhs;
	// struct MAv4 diff1;
	// MAreal result;
	// struct SAttractorParkedVehicle **where;
	// struct SAttractorParkedVehicle **i;
	float rhs = distSq_2d;
	uint32_t n = this->m_num_elements;
	if (n == this->m_max_elements) {
		if (this->m_is_sorted == false) {
			SAttractorParkedVehicle **first = this->m_array;
			SAttractorParkedVehicle **last = first + n;
			if (first != last) {
				int depth = 0;
				for (int k = (int)(last - first); k != 1; k >>= 1) {
					depth = depth + 1;
				}
				// PS2 argument order (a0..a4): first, last, 0, depth limit, comparator
				__introsort_loop_SAttractorParkedVehicle_____SAttractorParkedVehicle____int__attractor__InserterNearestPred_SAttractorParkedVehicle___(first, last, nullptr, depth << 1, this->m_pred);
				__final_insertion_sort_SAttractorParkedVehicle_____attractor__InserterNearestPred_SAttractorParkedVehicle___(first, last, this->m_pred);
			}
			this->m_is_sorted = true;
			n = this->m_num_elements;
		}
		MAv4 pos = ((attractor__Base *)(&this->m_array[n - 1]->m_base))->GetPosition();
		float dx = AP_F4(pos.m_Vector)[0] - AP_F4(this->m_pred.m_search_centre.m_Vector)[0];
		float dz = AP_F4(pos.m_Vector)[2] - AP_F4(this->m_pred.m_search_centre.m_Vector)[2];
		if (dx * dx + 0.0f + dz * dz < rhs) {
			return;
		}
		n = this->m_num_elements - 1;
		this->m_num_elements = n;
		SAttractorParkedVehicle **where = __lower_bound_SAttractorParkedVehicle_____float__attractor__InserterNearestPred_SAttractorParkedVehicle___int_(this->m_array, this->m_array + n, rhs, this->m_pred, nullptr);
		SAttractorParkedVehicle **end = this->m_array + this->m_num_elements;
		if (end == where) {
			*where = (SAttractorParkedVehicle *)(&attractor);
		} else {
			SAttractorParkedVehicle **i = end;
			do {
				*i = i[-1];
				i = i - 1;
			} while (i != where);
			*where = (SAttractorParkedVehicle *)(&attractor);
		}
	} else {
		this->m_array[n] = (SAttractorParkedVehicle *)(&attractor);
	}
	this->m_num_elements = this->m_num_elements + 1;
}

// 0x39ef30 attractor::ArrayInserterNearest<SAttractorParkedVehicle>::~ArrayInserterNearest
attractor__ArrayInserterNearest_SAttractorParkedVehicle_::~attractor__ArrayInserterNearest_SAttractorParkedVehicle_() {

  return;
}

// 0x3a85e0 attractor::Nearest<SAttractorCharacterSnapToLocation>::~Nearest
attractor__Nearest_SAttractorCharacterSnapToLocation_::~attractor__Nearest_SAttractorCharacterSnapToLocation_() {

  return;
}

// 0x3a86b8 attractor::Nearest<SAttractorCharacterSnapToLocation>::AddResult
void attractor__Nearest_SAttractorCharacterSnapToLocation_::AddResult(struct attractor__Base &attractor, float distSq_2d) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
  if (distSq_2d < this->m_nearest_distSq_2d) {
    this->m_nearest_distSq_2d = distSq_2d;
    this->m_nearest = (SAttractorCharacterSnapToLocation *)(&attractor);
  }
  return;
}

// 0x3a8f88 attractor::Nearest<attractor::Base>::~Nearest
attractor__Nearest_attractor__Base_::~attractor__Nearest_attractor__Base_() {

  return;
}

// 0x3a8fb8 attractor::Nearest<attractor::Base>::AddResult
void attractor__Nearest_attractor__Base_::AddResult(struct attractor__Base &attractor, float distSq_2d) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
  if (distSq_2d < this->m_nearest_distSq_2d) {
    this->m_nearest_distSq_2d = distSq_2d;
    this->m_nearest = (&attractor);
  }
  return;
}

// 0x3b0278 attractor::ArrayInserter<SAttractorTrafficLight>::~ArrayInserter
attractor__ArrayInserter_SAttractorTrafficLight_::~attractor__ArrayInserter_SAttractorTrafficLight_() {

  return;
}

// 0x3b02a8 attractor::ArrayInserter<SAttractorTrafficLight>::AddResult
void attractor__ArrayInserter_SAttractorTrafficLight_::AddResult(struct attractor__Base &attractor, float unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
  if (this->m_num_elements != this->m_max_elements) {
    this->m_array[this->m_num_elements] = (SAttractorTrafficLight *)(&attractor);
    this->m_num_elements = this->m_num_elements + 1;
  }
  return;
}

// 0x3b05e8 attractor::InserterNearestPred<SAttractorParticleEffect>::operator()
bool attractor__InserterNearestPred_SAttractorParticleEffect_::operator()(struct SAttractorParticleEffect *&lhs, struct SAttractorParticleEffect *&rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 diff1;
	// struct MAv4 diff2;
	// struct MAv4 &rhs;
	// MAreal result;
  float search_centre_x;
  float search_centre_x2;
  float search_centre_z;
  float search_centre_z2;
  MAv4 MVar5;
  
  MVar5 = ((attractor__Base *)(&lhs->m_base))->GetPosition();
  search_centre_x = AP_F4(MVar5.m_Vector)[0] - AP_F4((this->m_search_centre).m_Vector)[0];
  search_centre_z = AP_F4(MVar5.m_Vector)[2] - AP_F4((this->m_search_centre).m_Vector)[2];
  MVar5 = ((attractor__Base *)(&rhs->m_base))->GetPosition();
  search_centre_x2 = AP_F4(MVar5.m_Vector)[0] - AP_F4((this->m_search_centre).m_Vector)[0];
  search_centre_z2 = AP_F4(MVar5.m_Vector)[2] - AP_F4((this->m_search_centre).m_Vector)[2];
  return search_centre_x * search_centre_x + 0.0f + search_centre_z * search_centre_z < search_centre_x2 * search_centre_x2 + 0.0f + search_centre_z2 * search_centre_z2;
}

// 0x3b1128 attractor::ArrayInserterNearest<SAttractorParticleEffect>::AddResult
void attractor__ArrayInserterNearest_SAttractorParticleEffect_::AddResult(struct attractor__Base &attractor, float distSq_2d) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
	// struct SAttractorParticleEffect **__first;
	// struct SAttractorParticleEffect **__last;
	// int __n;
	// int __k;
	// struct SAttractorParticleEffect *&lhs;
	// float rhs;
	// struct MAv4 diff1;
	// MAreal result;
	// struct SAttractorParticleEffect **where;
	// struct SAttractorParticleEffect **i;
	float rhs = distSq_2d;
	uint32_t n = this->m_num_elements;
	if (n == this->m_max_elements) {
		if (this->m_is_sorted == false) {
			SAttractorParticleEffect **first = this->m_array;
			SAttractorParticleEffect **last = first + n;
			if (first != last) {
				int depth = 0;
				for (int k = (int)(last - first); k != 1; k >>= 1) {
					depth = depth + 1;
				}
				// PS2 argument order (a0..a4): first, last, 0, depth limit, comparator
				__introsort_loop_SAttractorParticleEffect_____SAttractorParticleEffect____int__attractor__InserterNearestPred_SAttractorParticleEffect___(first, last, nullptr, depth << 1, this->m_pred);
				__final_insertion_sort_SAttractorParticleEffect_____attractor__InserterNearestPred_SAttractorParticleEffect___(first, last, this->m_pred);
			}
			this->m_is_sorted = true;
			n = this->m_num_elements;
		}
		MAv4 pos = ((attractor__Base *)(&this->m_array[n - 1]->m_base))->GetPosition();
		float dx = AP_F4(pos.m_Vector)[0] - AP_F4(this->m_pred.m_search_centre.m_Vector)[0];
		float dz = AP_F4(pos.m_Vector)[2] - AP_F4(this->m_pred.m_search_centre.m_Vector)[2];
		if (dx * dx + 0.0f + dz * dz < rhs) {
			return;
		}
		n = this->m_num_elements - 1;
		this->m_num_elements = n;
		SAttractorParticleEffect **where = __lower_bound_SAttractorParticleEffect_____float__attractor__InserterNearestPred_SAttractorParticleEffect___int_(this->m_array, this->m_array + n, rhs, this->m_pred, nullptr);
		SAttractorParticleEffect **end = this->m_array + this->m_num_elements;
		if (end == where) {
			*where = (SAttractorParticleEffect *)(&attractor);
		} else {
			SAttractorParticleEffect **i = end;
			do {
				*i = i[-1];
				i = i - 1;
			} while (i != where);
			*where = (SAttractorParticleEffect *)(&attractor);
		}
	} else {
		this->m_array[n] = (SAttractorParticleEffect *)(&attractor);
	}
	this->m_num_elements = this->m_num_elements + 1;
}

// 0x3b12e8 attractor::ArrayInserterNearest<SAttractorParticleEffect>::~ArrayInserterNearest
attractor__ArrayInserterNearest_SAttractorParticleEffect_::~attractor__ArrayInserterNearest_SAttractorParticleEffect_() {

  return;
}

