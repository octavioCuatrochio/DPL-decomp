	// ori = lookfrom * lookbindInv, anim = lookanimfrom * lookbindInv (quaternion products)
	auto multiply = [](const float *a, const float *b, float *out) {
		out[0] = b[0] * a[3] + a[0] * b[3] + (a[1] * b[2] - b[1] * a[2]);
		out[1] = b[1] * a[3] + a[1] * b[3] + (a[2] * b[0] - b[2] * a[0]);
		out[2] = b[2] * a[3] + a[2] * b[3] + (a[0] * b[1] - b[0] * a[1]);
		out[3] = a[3] * b[3] - (a[0] * b[0] + a[1] * b[1] + a[2] * b[2]) * 1.0f;
	};
	MAq ori;
	MAq anim;
	multiply(AP_F4(m_data.m_qlookfrom.m_Quaternion), AP_F4(m_data.m_qlookbindInv.m_Quaternion), AP_F4(ori.m_Quaternion));
	multiply(AP_F4(m_data.m_qlookanimfrom.m_Quaternion), AP_F4(m_data.m_qlookbindInv.m_Quaternion), AP_F4(anim.m_Quaternion));
	return m_data.m_lookat.Looking(m, m_data.m_vlookfrom, ori, anim);
