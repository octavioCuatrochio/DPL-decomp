// STATUS: NOT STARTED

#ifndef PROJECTS_SHARED_D4_INCLUDE_CROSSPLATFORM_ATTRACTOR_COMPONENTS_H
#define PROJECTS_SHARED_D4_INCLUDE_CROSSPLATFORM_ATTRACTOR_COMPONENTS_H

enum EAttractorSubType {
	EAttractorSubType_None = 0,
	EAttractorSubType_None_First = 0,
	EAttractorSubType_None_Last = 1,
	EAttractorSubType_ParkedVehicle_First = 100,
	EAttractorSubType_ParkedVehicle_Generic = 101,
	EAttractorSubType_ParkedVehicle_FourWheelDrive = 102,
	EAttractorSubType_ParkedVehicle_Sports = 103,
	EAttractorSubType_ParkedVehicle_Truck = 104,
	EAttractorSubType_ParkedVehicle_Chopper = 105,
	EAttractorSubType_ParkedVehicle_SportsBike = 106,
	EAttractorSubType_ParkedVehicle_Motocross = 107,
	EAttractorSubType_ParkedVehicle_Last = 108,
	EAttractorSubType_AntiParking_First = 200,
	EAttractorSubType_AntiParking_Last = 201,
	EAttractorSubType_Tree_First = 300,
	EAttractorSubType_Tree_Small = 301,
	EAttractorSubType_Tree_Medium = 302,
	EAttractorSubType_Tree_Large = 303,
	EAttractorSubType_Tree_Last = 304,
	EAttractorSubType_StreetLight_First = 400,
	EAttractorSubType_StreetLight_GlowAndPool = 401,
	EAttractorSubType_StreetLight_GlowOnly = 402,
	EAttractorSubType_StreetLight_PoolOnly = 403,
	EAttractorSubType_StreetLight_NoCosmetics = 404,
	EAttractorSubType_StreetLight_Inside = 405,
	EAttractorSubType_StreetLight_SmallFlareGlowAndPool = 406,
	EAttractorSubType_StreetLight_SmallFlareGlowOnly = 407,
	EAttractorSubType_StreetLight_Last = 408,
	EAttractorSubType_TrafficLight_First = 500,
	EAttractorSubType_TrafficLight_Last = 501,
	EAttractorSubType_Sound_First = 600,
	EAttractorSubType_Sound_Last = 601,
	EAttractorSubType_ParticleEffect_First = 700,
	EAttractorSubType_ParticleEffect_Last = 701,
	EAttractorSubType_VolumeParticleEffect_First = 800,
	EAttractorSubType_VolumeParticleEffect_RuntimeLitter = 801,
	EAttractorSubType_VolumeParticleEffect_Last = 802,
	EAttractorSubType_Collectable_First = 900,
	EAttractorSubType_Collectable_Last = 901,
	EAttractorSubType_CharacterSnapToLocation_First = 1000,
	EAttractorSubType_CharacterSnapToLocation_Last = 1001,
	EAttractorSubType_GunEffect_First = 1100,
	EAttractorSubType_GunEffect_MuzzleFlashPistol = 1101,
	EAttractorSubType_GunEffect_ShellEject = 1102,
	EAttractorSubType_GunEffect_MuzzleFlashMachineGun = 1103,
	EAttractorSubType_GunEffect_Last = 1104,
	EAttractorSubType_GarageDisplayPosition_First = 1200,
	EAttractorSubType_GarageDisplayPosition_Last = 1201,
	EAttractorSubType_SoundVolume_First = 1300,
	EAttractorSubType_SoundVolume_AmbientLevel = 1301,
	EAttractorSubType_SoundVolume_Last = 1302,
	EAttractorSubType_EnvironmentLight_First = 1400,
	EAttractorSubType_EnvironmentLight_Ambient = 1401,
	EAttractorSubType_EnvironmentLight_Last = 1402,
	EAttractorSubType_ParkedPed_First = 1500,
	EAttractorSubType_ParkedPed_Generic = 1501,
	EAttractorSubType_ParkedPed_Cop = 1502,
	EAttractorSubType_ParkedPed_Armed = 1503,
	EAttractorSubType_ParkedPed_CarDriver = 1504,
	EAttractorSubType_ParkedPed_SportsCarDriver = 1505,
	EAttractorSubType_ParkedPed_TruckDriver = 1506,
	EAttractorSubType_ParkedPed_BikeRider = 1507,
	EAttractorSubType_ParkedPed_Hooker = 1508,
	EAttractorSubType_ParkedPed_BarrelFire = 1509,
	EAttractorSubType_ParkedPed_FoodVendor = 1510,
	EAttractorSubType_ParkedPed_Last = 1511,
	EAttractorSubType_Last = 1512
};

struct Base {
	uint16_t m_position_x;
	uint16_t m_position_y;
	uint16_t m_position_z;
	uint16_t m_flags;
	
	Base& operator=();
	Base();
	Base();
	uint32_t Properties();
	uint32_t Size();
	Base* Next();
	uint32_t GetAxis();
	EAttractorType GetType();
	EAttractorSubType GetSubType();
	MAv4 GetPosition();
	void SetAxis();
	void SetFlag();
	void SetPosition(MAv4ref pos, bool model_relative);
	void SetType(EAttractorType type);
	void SetSubType(EAttractorSubType subtype);
	bool TestIfSmashed();
	bool TestIfAnimating();
	bool ModelRelativePosition();
};

struct Direction {
	uint16_t m_direction;
	
	Direction& operator=();
	Direction();
	Direction();
	MAv4 GetDirection();
	void SetDirection(MAv4ref dir);
};

// warning: multiple differing types with the same name (size not equal)
struct RegionId {
	uint16_t m_region_id;
	
	RegionId& operator=();
	RegionId();
	RegionId();
	RegionId GetRegionId();
	void SetRegionId(RegionId &region_id);
};

struct InstanceIndex {
	uint16_t m_instance_index;
	
	InstanceIndex& operator=();
	InstanceIndex();
	InstanceIndex();
	uint32_t GetInstanceIndex();
	void SetInstanceIndex(uint32_t inst_index);
};

struct Orientation {
	uint16_t m_orientation_hi;
	uint16_t m_orientation_lo;
	
	Orientation& operator=();
	Orientation();
	Orientation();
	MAm4 GetAttractorToWorld(MAv4ref position);
	MAm4 GetRotation();
	void SetOrientation(MAm4ref rotation);
};

struct Colour {
	uint16_t m_colour;
	
	Colour& operator=();
	Colour();
	Colour();
	MAv4 GetColour();
	void SetColour(MAv4ref colour);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

EAttractorSubType EAttractorSubType attractor::impl::GetFirstSubTypeFor<void>(uint32_t type);
EAttractorSubType EAttractorSubType attractor::impl::GetLastSubTypeFor<void>(uint32_t type);

#endif // PROJECTS_SHARED_D4_INCLUDE_CROSSPLATFORM_ATTRACTOR_COMPONENTS_H
