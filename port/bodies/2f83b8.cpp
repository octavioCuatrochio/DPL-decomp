	this->hasdamage = dmg.sCVehicleCreationDamage::Fill(pVehicle) ? 1 : 0;
	this->hasbullets = blt.sCVehicleCreationBullets::Fill(pVehicle) ? 1 : 0;
	this->isblownup = (pVehicle->m_bKaboomed != false || pVehicle->m_bExploded != false) ? 1 : 0;
