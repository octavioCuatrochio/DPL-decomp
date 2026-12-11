	this->Release(false);
	MAv4 position = this->GetPosition();
	float fHeading = this->GetHeading();
	ECharacterType characterType = this->GetCharacterType();
	ECharacterRoles eRole = this->GetRole();
	float health = this->GetHealth();
	this->Initialise(position, fHeading, characterType, eACond_Default, eRole, nullptr, false, CAutoPtr_IWeapon_int_{nullptr}, nullptr, CAutoPtr_ICharacter_int_{nullptr}, false, health, false, false);
