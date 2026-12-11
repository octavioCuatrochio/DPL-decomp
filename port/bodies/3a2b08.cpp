	// Hand-written from the asm (0x3a2b08): the override moving object's position, else the last
	// known position.
	SDependentObjectReference r = this->m_ref;
	SPositionalStuff &ps = r.list->m_positional;
	if (ps.piOverrideMovingObject != nullptr) {
		return ps.piOverrideMovingObject->GetPosition();
	}
	return ps.v4LastKnownPosition;
