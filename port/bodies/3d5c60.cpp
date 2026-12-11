	if ((int)newstate < (int)(uint)(unsigned char)this->window.state) {
		return;
	}
	bool bulletProof = false;
	if (1 < (int)newstate && !bNoBulletProof) {
		bulletProof = nVehicleHackyWorkAroundAnnoyances__HasBulletproofGlass(pOwner);
	}
	if (bulletProof) {
		return;
	}
	if (nVehicleHackyWorkAroundAnnoyances__IsIndestructible(pOwner)) {
		return;
	}
	bool hasWindow = nVehicleHackyWorkAroundAnnoyances__HasWindow(pOwner, this);
	if (newstate == eFrosty && this->window.state != eFrosty && hasWindow) {
		nVehicleHackyWorkAroundAnnoyances__WindowFrostEvent(pOwner);
	}
	if (newstate == eSmashed && this->window.state != eSmashed && hasWindow) {
		this->GlassShatter(pOwner);
	}
	if (this->window.hits < 2 && newstate == eFrosty) {
		this->window.hits = 2;
	}
	if (this->window.hits < 3 && newstate == eSmashed) {
		this->window.hits = 3;
	}
	this->window.state = newstate;
