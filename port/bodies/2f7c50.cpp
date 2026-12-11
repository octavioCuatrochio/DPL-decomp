	MAm4 matt = this->m_piQueryHandling.m_pPointer->GetMatrix();
	this->CorrectVehicleOrigin(matt);
	m4VehicleMatrix = matt;
	inverse.invertRotateTranslate(m4VehicleMatrix);
