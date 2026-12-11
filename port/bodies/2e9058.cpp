	float smokeAlpha = 0.0f;
	this->DoSpinningDebris();
	if (0.25f <= this->m_30Hztimer) {
		return;
	}
	if (this->m_EngineDamage.pEngineSmoke != nullptr) {
		int smokeAction = 3;
		if (this->m_bExploded == false) {
			smokeAction = 1;
			if (!this->m_piHandling.m_pPointer->IsSunk()) {
				smokeAction = 0;
				if (1.0f <= this->QueryVehicleDamageInternal()) {
					smokeAction = 2;
				}
			}
		}
		if (smokeAction == 1) {
			this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
			this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
			((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
		}
	}
	if (this->QueryVehicleDamageInternal() <= 1e-05f) {
		if (this->m_EngineDamage.pEngineSmoke == nullptr) {
			return;
		}
		this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
		this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
		((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
		this->m_EngineDamage.nocollidetime = 0.0f;
		this->m_EngineDamage.engineFireSound = 0.0f;
		this->m_EngineDamage.pEngineSmoke = nullptr;
		this->m_EngineDamage.fuse = 0.0f;
		return;
	}
	this->GetVelocity();
	if (this->m_piHandling.m_pPointer->GetPhysicsState() == eSleep && this->m_EngineDamage.pEngineSmoke != nullptr) {
		float worstDamage = this->m_IDBar < this->m_BDBar ? this->m_BDBar : this->m_IDBar;
		if (0.99f < worstDamage) {
			if (this->m_bChassisBroken == false) {
				return;
			}
			IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
			float ex = AP_F4(spec->m_Engine.pos.m_Vector)[0];
			float ey = AP_F4(spec->m_Engine.pos.m_Vector)[1];
			float ez = AP_F4(spec->m_Engine.pos.m_Vector)[2];
			if (1.0f < ex * ex + ey * ey + ez * ez + 0.0f) {
				this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
				this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
				((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
			}
			return;
		}
	}
	bool wantSmoke = false;
	bool wantFire = false;
	smokeAlpha = 0.0f;
	IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	if (!this->m_piHandling.m_pPointer->IsSunk() && spec->m_Engine.ispresent != false && spec->m_Engine.DPID != -1) {
		cDamageSection *pDSec = nullptr;
		CVehicle__cDamageSectionHolder *dsecs = this->m_pDSecs;
		float level = this->m_BDBar < this->m_IDBar ? this->m_IDBar : this->m_BDBar;
		if (dsecs != nullptr) {
			pDSec = &dsecs->m_DSecs[spec->m_Engine.DPID];
		}
		level = level < this->m_Temp ? this->m_Temp : level;
		if (dsecs == nullptr || (pDSec != nullptr && (int)pDSec->GetState() < 4)) {
			if (0.3f < level) {
				wantFire = 0.99f < level;
				wantSmoke = true;
				if (wantFire) {
					smokeAlpha = 1.0f;
					this->m_EngineDamage.engineFireSound = 1.0f;
				} else {
					level = level * 1.010101f;
					this->m_EngineDamage.engineFireSound = smokeAlpha;
					level = level < 1.0f ? level : 1.0f;
					smokeAlpha = smokeAlpha < level ? level : smokeAlpha;
				}
			}
			if (0.0f < this->m_EngineDamage.fuse ||
			    (1.0f <= this->QueryVehicleDamageInternal() &&
			     !((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleCanGoCritical())) {
				smokeAlpha = 1.0f;
				wantSmoke = true;
				wantFire = true;
				this->m_EngineDamage.engineFireSound = 1.0f;
			}
		}
	}
	if ((wantSmoke || wantFire) && this->m_EngineDamage.pEngineSmoke == nullptr) {
		CAutoPtr_IObjectGetSFX_int_ iobj;
		iobj.m_pPointer = (IObjectGetSFX *)this;
		((CISFXServer *)this->m_piSFXServer.m_pPointer)->CISFXServer::GetEngineSmokeFX(iobj, this->m_EngineDamage.pEngineSmoke);
	}
	if (this->m_EngineDamage.pEngineSmoke == nullptr) {
		return;
	}
	this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
	this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
	if (wantSmoke || wantFire) {
		MAm4 m4VehicleMatrix = this->GetMatrix();
		float ex = AP_F4(spec->m_Engine.pos.m_Vector)[0];
		float ey = AP_F4(spec->m_Engine.pos.m_Vector)[1];
		float ez = AP_F4(spec->m_Engine.pos.m_Vector)[2];
		float ew = AP_F4(spec->m_Engine.pos.m_Vector)[3];
		CVSfxEngineSmoke *smoke = this->m_EngineDamage.pEngineSmoke;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(smoke->m_v4Position.m_Vector)[lane] =
				AP_F4(m4VehicleMatrix.m_Matrix.col[0])[lane] * ex + AP_F4(m4VehicleMatrix.m_Matrix.col[1])[lane] * ey +
				AP_F4(m4VehicleMatrix.m_Matrix.col[2])[lane] * ez + AP_F4(m4VehicleMatrix.m_Matrix.col[3])[lane] * ew;
		}
		MAv4 velocity = this->GetVelocity();
		smoke = this->m_EngineDamage.pEngineSmoke;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(smoke->m_v4Direction.m_Vector)[lane] = AP_F4(velocity.m_Vector)[lane];
		}
		this->m_EngineDamage.pEngineSmoke->m_fSmokeRatio = smokeAlpha;
	}
	if (wantSmoke) {
		this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = true;
	}
	if (wantFire) {
		this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = true;
	}
