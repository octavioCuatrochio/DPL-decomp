	static MAv4 vehicleShootOffset[14][7];
	static bool initialised = false;
	if (!initialised) {
		AP_F4(vehicleShootOffset[0][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[0][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[0][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[0][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[1][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[1][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[1][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[1][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[1][1].m_Vector)[0] = 0.4169999957084656f;
		AP_F4(vehicleShootOffset[1][1].m_Vector)[1] = 0.5630000233650208f;
		AP_F4(vehicleShootOffset[1][1].m_Vector)[2] = -0.1469999998807907f;
		AP_F4(vehicleShootOffset[1][2].m_Vector)[0] = -0.45899999141693115f;
		AP_F4(vehicleShootOffset[1][2].m_Vector)[1] = 0.7630000114440918f;
		AP_F4(vehicleShootOffset[1][2].m_Vector)[2] = 0.05299999937415123f;
		AP_F4(vehicleShootOffset[2][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[2][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[2][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[2][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[3][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[3][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[3][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[3][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[4][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[4][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[4][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[4][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[4][1].m_Vector)[0] = 0.6790000200271606f;
		AP_F4(vehicleShootOffset[4][1].m_Vector)[1] = 0.5040000081062317f;
		AP_F4(vehicleShootOffset[4][1].m_Vector)[2] = -0.029999999329447746f;
		AP_F4(vehicleShootOffset[4][2].m_Vector)[0] = -0.5860000252723694f;
		AP_F4(vehicleShootOffset[4][2].m_Vector)[1] = 0.574999988079071f;
		AP_F4(vehicleShootOffset[4][2].m_Vector)[2] = 0.26100000739097595f;
		AP_F4(vehicleShootOffset[5][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[5][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[5][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[5][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[5][1].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[5][1].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[5][1].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[5][1].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[5][2].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[5][2].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[5][2].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[5][2].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[5][3].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[5][3].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[5][3].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[5][3].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[5][4].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[5][4].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[5][4].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[5][4].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[6][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[6][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[6][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[6][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[6][1].m_Vector)[0] = -0.3529999852180481f;
		AP_F4(vehicleShootOffset[6][1].m_Vector)[1] = 0.33899998664855957f;
		AP_F4(vehicleShootOffset[6][1].m_Vector)[2] = 0.10000000149011612f;
		AP_F4(vehicleShootOffset[7][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[7][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[7][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[7][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[7][1].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[7][1].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[7][1].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[7][1].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[7][2].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[7][2].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[7][2].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[7][2].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[7][3].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[7][3].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[7][3].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[7][3].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[7][4].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[7][4].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[7][4].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[7][4].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[8][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[8][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[8][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[8][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[8][1].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[8][1].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[8][1].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[8][1].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[8][2].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[8][2].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[8][2].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[8][2].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[8][3].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[8][3].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[8][3].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[8][3].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[8][4].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[8][4].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[8][4].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[8][4].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[9][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[9][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[9][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[9][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[9][1].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[9][1].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[9][1].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[9][1].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[9][2].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[9][2].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[9][2].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[9][2].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[9][3].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[9][3].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[9][3].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[9][3].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[9][4].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[9][4].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[9][4].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[9][4].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[10][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[10][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[10][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[10][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[10][1].m_Vector)[0] = 0.4350000023841858f;
		AP_F4(vehicleShootOffset[10][1].m_Vector)[1] = 0.6029999852180481f;
		AP_F4(vehicleShootOffset[10][1].m_Vector)[2] = 0.0010000000474974513f;
		AP_F4(vehicleShootOffset[10][2].m_Vector)[0] = -0.3580000102519989f;
		AP_F4(vehicleShootOffset[10][2].m_Vector)[1] = 0.6970000267028809f;
		AP_F4(vehicleShootOffset[10][2].m_Vector)[2] = -0.004900000058114529f;
		AP_F4(vehicleShootOffset[10][3].m_Vector)[0] = 0.38100001215934753f;
		AP_F4(vehicleShootOffset[10][3].m_Vector)[1] = 0.765999972820282f;
		AP_F4(vehicleShootOffset[10][3].m_Vector)[2] = 0.5139999985694885f;
		AP_F4(vehicleShootOffset[10][4].m_Vector)[0] = -0.4300000071525574f;
		AP_F4(vehicleShootOffset[10][4].m_Vector)[1] = 0.6449999809265137f;
		AP_F4(vehicleShootOffset[10][4].m_Vector)[2] = 0.04100000113248825f;
		AP_F4(vehicleShootOffset[11][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[11][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[11][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[11][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[11][1].m_Vector)[0] = 0.6650000214576721f;
		AP_F4(vehicleShootOffset[11][1].m_Vector)[1] = 0.5809999704360962f;
		AP_F4(vehicleShootOffset[11][1].m_Vector)[2] = 0.09000000357627869f;
		AP_F4(vehicleShootOffset[11][2].m_Vector)[0] = -0.46700000762939453f;
		AP_F4(vehicleShootOffset[11][2].m_Vector)[1] = 0.6800000071525574f;
		AP_F4(vehicleShootOffset[11][2].m_Vector)[2] = 0.01899999938905239f;
		AP_F4(vehicleShootOffset[12][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[12][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[12][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[12][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[12][1].m_Vector)[0] = -0.28999999165534973f;
		AP_F4(vehicleShootOffset[12][1].m_Vector)[1] = 0.33899998664855957f;
		AP_F4(vehicleShootOffset[12][1].m_Vector)[2] = 0.009999999776482582f;
		AP_F4(vehicleShootOffset[13][0].m_Vector)[0] = AP_F4(ShootPositionOffset_Standing.m_Vector)[0];
		AP_F4(vehicleShootOffset[13][0].m_Vector)[1] = AP_F4(ShootPositionOffset_Standing.m_Vector)[1];
		AP_F4(vehicleShootOffset[13][0].m_Vector)[2] = AP_F4(ShootPositionOffset_Standing.m_Vector)[2];
		AP_F4(vehicleShootOffset[13][0].m_Vector)[3] = AP_F4(ShootPositionOffset_Standing.m_Vector)[3];
		AP_F4(vehicleShootOffset[13][1].m_Vector)[0] = -0.3179999887943268f;
		AP_F4(vehicleShootOffset[13][1].m_Vector)[1] = 0.3840000033378601f;
		AP_F4(vehicleShootOffset[13][1].m_Vector)[2] = -0.050999999046325684f;
		initialised = true;
	}
	if (vehicleType == Pickup) {
		vehicleType = FWD;
	}
	if (vehicleType == Sedan) {
		vehicleType = Generic;
	}
	switch (vehicleType) {
	case None:
		break;
	case SportsCar:
	case Truck:
	case FWD:
		if (eCharPositionType_FrontRight < position) {
			if (position < eCharPositionType_BackLeft) {
				return vehicleShootOffset[10][position];
			}
			if (position < eCharPositionType_End) break;
		}
		return vehicleShootOffset[vehicleType][position];
	default:
		if (eCharPositionType_BackRight < position || position < eCharPositionType_BackLeft) {
			return vehicleShootOffset[vehicleType][position];
		}
		break;
	case SportsBike:
	case Motocross:
	case Chopper:
		return vehicleShootOffset[vehicleType][1];
	}
	return ::ShootPositionOffset_Standing;
