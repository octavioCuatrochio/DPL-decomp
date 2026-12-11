	float half = scale * 0.5f;
	const IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	MAv3 exbox;
	AP_F4(exbox.m_Vector)[2] = spec->m_Bounds[2] * half;
	AP_F4(exbox.m_Vector)[0] = spec->m_Bounds[0] * half;
	AP_F4(exbox.m_Vector)[1] = spec->m_Bounds[1] * half;
	AP_F4(exbox.m_Vector)[3] = 0.0f;
	MAm4 matt = ((IHandlingInternal *)this->m_piQueryHandling.m_pPointer)->GetMatrix();
	this->CorrectVehicleOrigin(matt);
	MAm4 m4VehicleMatrix = matt;
	PHbaseObj *ignoreme[21];
	ignoreme[0] = (PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject();
	int count = 1;
	int remaining = 0x14;
	if (this->m_pDSecs != nullptr && 0 < this->m_NumDS) {
		int i = 0;
		while (true) {
			PHobject *phys = this->m_pDSecs->m_DSecs[i].GetPhysics();
			if (phys != nullptr) {
				ignoreme[count] = (PHbaseObj *)phys;
				count = count + 1;
				remaining = remaining - 1;
			}
			i = i + 1;
			if (this->m_NumDS <= i || remaining == 0) {
				break;
			}
		}
	}
	return (uint)phBoxCollisionWithWorld(g_physics_engine, &m4VehicleMatrix, ignoreme, count, &exbox, resultlist, maxresults);
