// STATUS: NOT STARTED

#include "AttractorDynamicMap.h"

typedef fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > TCIter;

__vtbl_ptr_type attractor::Store<SAttractorParkedPed, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedPed, 0>::~Store,
		/* .__delta2 = */ 32072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedPed, 0>::Clear,
		/* .__delta2 = */ 32464
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedPed, 0>::Add,
		/* .__delta2 = */ 32472
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedPed, 0>::Get,
		/* .__delta2 = */ 32480
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedPed, 0>::Delete,
		/* .__delta2 = */ 32488
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorEnvironmentLight, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorEnvironmentLight, 0>::~Store,
		/* .__delta2 = */ 32024
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorEnvironmentLight, 0>::Clear,
		/* .__delta2 = */ 32496
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorEnvironmentLight, 0>::Add,
		/* .__delta2 = */ 32504
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorEnvironmentLight, 0>::Get,
		/* .__delta2 = */ 32512
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorEnvironmentLight, 0>::Delete,
		/* .__delta2 = */ 32520
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorSoundVolume, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSoundVolume, 0>::~Store,
		/* .__delta2 = */ 31976
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSoundVolume, 0>::Clear,
		/* .__delta2 = */ 32528
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSoundVolume, 0>::Add,
		/* .__delta2 = */ 32536
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSoundVolume, 0>::Get,
		/* .__delta2 = */ 32544
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSoundVolume, 0>::Delete,
		/* .__delta2 = */ 32552
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorGarageDisplayPosition, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGarageDisplayPosition, 0>::~Store,
		/* .__delta2 = */ 31928
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGarageDisplayPosition, 0>::Clear,
		/* .__delta2 = */ 32560
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGarageDisplayPosition, 0>::Add,
		/* .__delta2 = */ 32568
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGarageDisplayPosition, 0>::Get,
		/* .__delta2 = */ 32576
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGarageDisplayPosition, 0>::Delete,
		/* .__delta2 = */ 32584
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorGunEffect, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGunEffect, 0>::~Store,
		/* .__delta2 = */ 31880
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGunEffect, 0>::Clear,
		/* .__delta2 = */ 32592
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGunEffect, 0>::Add,
		/* .__delta2 = */ 32600
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGunEffect, 0>::Get,
		/* .__delta2 = */ 32608
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorGunEffect, 0>::Delete,
		/* .__delta2 = */ 32616
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorCharacterSnapToLocation, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCharacterSnapToLocation, 0>::~Store,
		/* .__delta2 = */ 31832
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCharacterSnapToLocation, 0>::Clear,
		/* .__delta2 = */ 32624
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCharacterSnapToLocation, 0>::Add,
		/* .__delta2 = */ 32632
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCharacterSnapToLocation, 0>::Get,
		/* .__delta2 = */ 32640
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCharacterSnapToLocation, 0>::Delete,
		/* .__delta2 = */ 32648
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorCollectable, 200> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCollectable, 200>::~Store,
		/* .__delta2 = */ 31736
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCollectable, 200>::Clear,
		/* .__delta2 = */ 31008
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCollectable, 200>::Add,
		/* .__delta2 = */ 32656
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCollectable, 200>::Get,
		/* .__delta2 = */ -32744
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorCollectable, 200>::Delete,
		/* .__delta2 = */ -32736
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorVolumeParticleEffect, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorVolumeParticleEffect, 0>::~Store,
		/* .__delta2 = */ 31688
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorVolumeParticleEffect, 0>::Clear,
		/* .__delta2 = */ -32672
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorVolumeParticleEffect, 0>::Add,
		/* .__delta2 = */ -32664
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorVolumeParticleEffect, 0>::Get,
		/* .__delta2 = */ -32656
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorVolumeParticleEffect, 0>::Delete,
		/* .__delta2 = */ -32648
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorParticleEffect, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParticleEffect, 0>::~Store,
		/* .__delta2 = */ 31640
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParticleEffect, 0>::Clear,
		/* .__delta2 = */ -32640
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParticleEffect, 0>::Add,
		/* .__delta2 = */ -32632
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParticleEffect, 0>::Get,
		/* .__delta2 = */ -32624
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParticleEffect, 0>::Delete,
		/* .__delta2 = */ -32616
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorSound, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSound, 0>::~Store,
		/* .__delta2 = */ 31592
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSound, 0>::Clear,
		/* .__delta2 = */ -32608
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSound, 0>::Add,
		/* .__delta2 = */ -32600
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSound, 0>::Get,
		/* .__delta2 = */ -32592
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorSound, 0>::Delete,
		/* .__delta2 = */ -32584
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorTrafficLight, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTrafficLight, 0>::~Store,
		/* .__delta2 = */ 31544
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTrafficLight, 0>::Clear,
		/* .__delta2 = */ -32576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTrafficLight, 0>::Add,
		/* .__delta2 = */ -32568
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTrafficLight, 0>::Get,
		/* .__delta2 = */ -32560
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTrafficLight, 0>::Delete,
		/* .__delta2 = */ -32552
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorStreetLight, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorStreetLight, 0>::~Store,
		/* .__delta2 = */ 31496
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorStreetLight, 0>::Clear,
		/* .__delta2 = */ -32544
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorStreetLight, 0>::Add,
		/* .__delta2 = */ -32536
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorStreetLight, 0>::Get,
		/* .__delta2 = */ -32528
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorStreetLight, 0>::Delete,
		/* .__delta2 = */ -32520
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorTree, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTree, 0>::~Store,
		/* .__delta2 = */ 31448
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTree, 0>::Clear,
		/* .__delta2 = */ -32512
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTree, 0>::Add,
		/* .__delta2 = */ -32504
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTree, 0>::Get,
		/* .__delta2 = */ -32496
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorTree, 0>::Delete,
		/* .__delta2 = */ -32488
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorAntiParking, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorAntiParking, 0>::~Store,
		/* .__delta2 = */ 31400
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorAntiParking, 0>::Clear,
		/* .__delta2 = */ -32480
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorAntiParking, 0>::Add,
		/* .__delta2 = */ -32472
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorAntiParking, 0>::Get,
		/* .__delta2 = */ -32464
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorAntiParking, 0>::Delete,
		/* .__delta2 = */ -32456
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorParkedVehicle, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedVehicle, 0>::~Store,
		/* .__delta2 = */ 31352
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedVehicle, 0>::Clear,
		/* .__delta2 = */ -32448
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedVehicle, 0>::Add,
		/* .__delta2 = */ -32440
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedVehicle, 0>::Get,
		/* .__delta2 = */ -32432
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorParkedVehicle, 0>::Delete,
		/* .__delta2 = */ -32424
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::Store<SAttractorNone, 0> virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorNone, 0>::~Store,
		/* .__delta2 = */ 31304
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorNone, 0>::Clear,
		/* .__delta2 = */ -32416
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorNone, 0>::Add,
		/* .__delta2 = */ -32408
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorNone, 0>::Get,
		/* .__delta2 = */ -32400
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Store<SAttractorNone, 0>::Delete,
		/* .__delta2 = */ -32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

Handle INVALID_ATTRACTOR_HANDLE;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

DynamicMap* attractor::DynamicMap::DynamicMap() {
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	size_t s;
	Store<SAttractorNone,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorParkedVehicle,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorAntiParking,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorTree,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorStreetLight,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorTrafficLight,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorSound,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorParticleEffect,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorVolumeParticleEffect,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorCollectable,200> *this;
	IStore *this;
	IInterface *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	Store<SAttractorCharacterSnapToLocation,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorGunEffect,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorGarageDisplayPosition,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorSoundVolume,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorEnvironmentLight,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorParkedPed,0> *this;
	IStore *this;
	IInterface *this;
}

Handle attractor::DynamicMap::Add(Base *attractor) {
	EAttractorType type;
	MAv4 pos;
	StorageHandle storage_handle;
	Base *this;
	MAv4 *this;
	DynamicMap *this;
	float pos_x;
	float pos_z;
	float pos;
	DynamicMap *this;
	float pos;
	DynamicMap *this;
	DynamicMap *this;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	Handle *this;
	uint32_t issue;
}

void attractor::DynamicMap::Delete(Handle handle) {
	Handle &lhs;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	size_t seg;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > at;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > new_iter;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &new_iter;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &old_iter;
	size_t seg;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	ptrdiff_t s;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
}

void attractor::DynamicMap::Update(Handle &handle, Base *attractor) {
	uint32_t type;
	MAv4 pos;
	Handle &lhs;
	Base *this;
	MAv4 *this;
	DynamicMap *this;
	float pos_x;
	float pos_z;
	float pos;
	DynamicMap *this;
	float pos;
	DynamicMap *this;
	DynamicMap *this;
	StorageHandle storage_handle;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	size_t seg;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > at;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > new_iter;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &new_iter;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &old_iter;
	size_t seg;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	ptrdiff_t s;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
}

void attractor::DynamicMap::FindAttractors(Search &search, AccessorObjectBase &accessor) {
	uint32_t seg_min_x;
	uint32_t seg_max_x;
	uint32_t seg_max_z;
	float radiusSq;
	MAv4 *this;
	MAreal result;
	DynamicMap *this;
	MAv4 *this;
	DynamicMap *this;
	MAv4 *this;
	MAreal result;
	DynamicMap *this;
	MAv4 *this;
	DynamicMap *this;
	uint32_t seg_z;
	uint32_t seg_x;
	TCIter attr;
	DynamicMap *this;
	uint32_t unclamped_grid_coord_x;
	uint32_t unclamped_grid_coord_z;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	float diff_x;
	float diff_z;
	float distSq;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > __lower_bound<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, EAttractorType, int>(fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, EAttractorType &__val) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __middle;
	ptrdiff_t &__n;
	int &__n;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	EAttractorType &type;
}

fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > __lower_bound<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, unsigned int, int>(fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, unsigned int &__val) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __middle;
	ptrdiff_t &__n;
	int &__n;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	uint32_t &attractor_type;
}

fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > __lower_bound<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, EAttractorType, int>(fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, EAttractorType &__val) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __middle;
	ptrdiff_t &__n;
	int &__n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	EAttractorType &type;
}

void attractor::Store<SAttractorCollectable, 200>::Clear() {
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

void fuz::fixed_list<attractor::Store<SAttractorCollectable, 200>::Element, 200, ri::fuz_container_failure_policy>::push_front(Element &val) {
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Element &val;
	fixed_node<attractor::Store<SAttractorCollectable,200>::Element,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Element &from;
	fixed_node<attractor::Store<SAttractorCollectable,200>::Element,fuz::fixed_list_node_pointers> *to;
	void *place;
	Element &val;
	Element &from;
	fixed_node<attractor::Store<SAttractorCollectable,200>::Element,fuz::fixed_list_node_pointers> *to;
	void *place;
	Element &val;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

EAttractorType attractor::Base::GetType() {}

uint32_t attractor::GetSize(uint32_t type) {}

void attractor::Store<SAttractorNone, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorParkedVehicle, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorAntiParking, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorTree, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorStreetLight, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorTrafficLight, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorSound, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorParticleEffect, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorVolumeParticleEffect, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorCollectable, 200>::~Store(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IStore *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void attractor::Store<SAttractorCharacterSnapToLocation, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorGunEffect, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorGarageDisplayPosition, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorSoundVolume, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorEnvironmentLight, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::Store<SAttractorParkedPed, 0>::~Store(int __in_chrg) {
	IStore *this;
	IInterface *this;
}

void attractor::DynamicMap::Initialise() {
	uint32_t i;
}

fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ri::segmented_list<256, fuz::fixed_list<attractor::dynamic_map::Element, 1000, ri::fuz_container_failure_policy> >::insert(size_t seg, fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > at, Element &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > new_iter;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > at;
	Element &val;
	fixed_list_node_pointers *at_prev;
	Element &val;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<attractor::dynamic_map::Element,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<attractor::dynamic_map::Element,fuz::fixed_list_node_pointers> *to;
	Element &from;
	void *place;
	Element &val;
	fixed_node<attractor::dynamic_map::Element,fuz::fixed_list_node_pointers> *to;
	Element &from;
	void *place;
	Element &val;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	size_t seg;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &old_iter;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &new_iter;
	ptrdiff_t s;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
}

Base& attractor::DynamicMap::Get(Handle handle) {}

void attractor::Store<SAttractorParkedPed, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorParkedPed, 0>::Add() {}

Base& attractor::Store<SAttractorParkedPed, 0>::Get() {}

void attractor::Store<SAttractorParkedPed, 0>::Delete() {}

void attractor::Store<SAttractorEnvironmentLight, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorEnvironmentLight, 0>::Add() {}

Base& attractor::Store<SAttractorEnvironmentLight, 0>::Get() {}

void attractor::Store<SAttractorEnvironmentLight, 0>::Delete() {}

void attractor::Store<SAttractorSoundVolume, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorSoundVolume, 0>::Add() {}

Base& attractor::Store<SAttractorSoundVolume, 0>::Get() {}

void attractor::Store<SAttractorSoundVolume, 0>::Delete() {}

void attractor::Store<SAttractorGarageDisplayPosition, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorGarageDisplayPosition, 0>::Add() {}

Base& attractor::Store<SAttractorGarageDisplayPosition, 0>::Get() {}

void attractor::Store<SAttractorGarageDisplayPosition, 0>::Delete() {}

void attractor::Store<SAttractorGunEffect, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorGunEffect, 0>::Add() {}

Base& attractor::Store<SAttractorGunEffect, 0>::Get() {}

void attractor::Store<SAttractorGunEffect, 0>::Delete() {}

void attractor::Store<SAttractorCharacterSnapToLocation, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorCharacterSnapToLocation, 0>::Add() {}

Base& attractor::Store<SAttractorCharacterSnapToLocation, 0>::Get() {}

void attractor::Store<SAttractorCharacterSnapToLocation, 0>::Delete() {}

StorageHandle attractor::Store<SAttractorCollectable, 200>::Add(Base *base) {
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Base &rhs;
}

Base& attractor::Store<SAttractorCollectable, 200>::Get(StorageHandle handle) {}

void attractor::Store<SAttractorCollectable, 200>::Delete(StorageHandle handle) {
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

void attractor::Store<SAttractorVolumeParticleEffect, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorVolumeParticleEffect, 0>::Add() {}

Base& attractor::Store<SAttractorVolumeParticleEffect, 0>::Get() {}

void attractor::Store<SAttractorVolumeParticleEffect, 0>::Delete() {}

void attractor::Store<SAttractorParticleEffect, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorParticleEffect, 0>::Add() {}

Base& attractor::Store<SAttractorParticleEffect, 0>::Get() {}

void attractor::Store<SAttractorParticleEffect, 0>::Delete() {}

void attractor::Store<SAttractorSound, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorSound, 0>::Add() {}

Base& attractor::Store<SAttractorSound, 0>::Get() {}

void attractor::Store<SAttractorSound, 0>::Delete() {}

void attractor::Store<SAttractorTrafficLight, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorTrafficLight, 0>::Add() {}

Base& attractor::Store<SAttractorTrafficLight, 0>::Get() {}

void attractor::Store<SAttractorTrafficLight, 0>::Delete() {}

void attractor::Store<SAttractorStreetLight, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorStreetLight, 0>::Add() {}

Base& attractor::Store<SAttractorStreetLight, 0>::Get() {}

void attractor::Store<SAttractorStreetLight, 0>::Delete() {}

void attractor::Store<SAttractorTree, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorTree, 0>::Add() {}

Base& attractor::Store<SAttractorTree, 0>::Get() {}

void attractor::Store<SAttractorTree, 0>::Delete() {}

void attractor::Store<SAttractorAntiParking, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorAntiParking, 0>::Add() {}

Base& attractor::Store<SAttractorAntiParking, 0>::Get() {}

void attractor::Store<SAttractorAntiParking, 0>::Delete() {}

void attractor::Store<SAttractorParkedVehicle, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorParkedVehicle, 0>::Add() {}

Base& attractor::Store<SAttractorParkedVehicle, 0>::Get() {}

void attractor::Store<SAttractorParkedVehicle, 0>::Delete() {}

void attractor::Store<SAttractorNone, 0>::Clear() {}

StorageHandle attractor::Store<SAttractorNone, 0>::Add() {}

Base& attractor::Store<SAttractorNone, 0>::Get() {}

void attractor::Store<SAttractorNone, 0>::Delete() {}

void ri::segmented_list<256, fuz::fixed_list<attractor::dynamic_map::Element, 1000, ri::fuz_container_failure_policy> >::clear() {
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	size_t s;
}

uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type) {}

void _GLOBAL_$I$z__Projects_Driver4_Attractor_AttractorDynamicMap.cppWFaaaa() {}
