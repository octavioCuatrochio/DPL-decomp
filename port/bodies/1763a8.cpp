	float component = 1.0f;
	char *found = strstr(pstr, "r=");
	if (found != nullptr && sscanf(found, "r=%f", &component) == 1) {
		AP_F4(col.m_Vector)[0] = component * 0.003921569f;
	}
	found = strstr(pstr, "g=");
	if (found != nullptr && sscanf(found, "g=%f", &component) == 1) {
		AP_F4(col.m_Vector)[1] = component * 0.003921569f;
	}
	found = strstr(pstr, "b=");
	if (found != nullptr && sscanf(found, "b=%f", &component) == 1) {
		AP_F4(col.m_Vector)[2] = component * 0.003921569f;
	}
	return true;
