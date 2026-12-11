// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXSKIDMARKS_H
#define PROJECTS_DRIVER4_SFX_SFXSKIDMARKS_H

struct Vert {
	uint16_t m_x;
	uint16_t m_y;
	uint16_t m_z;
	
	Vert& operator=();
	Vert();
	Vert();
	void set(MAv4ref pos);
	MAv4 get();
};

struct VertPair {
	Vert m_v0;
	Vert m_v1;
	uint8_t m_u;
	uint8_t m_alpha;
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	EState_NotSkidding = 0,
	EState_SkidStart = 1,
	EState_Skidding = 2,
	EState_SkidFadeOut = 3
};

struct CVSkidmark {
private:
	VertPair m_vertices[300];
	MAv4 m_current_position;
	MAv4 m_previous_position;
	MAv4 m_current_direction;
	EState m_skid_state;
	CAutoPtr<IModelContainer,int> m_model_container;
	PI_MODEL_HANDLE m_model_handle;
	MAreal m_skid_width;
	MAreal m_skid_alpha;
	MAreal m_alpha_ramp;
	MAreal m_current_texture_U;
	MAreal m_previous_texture_U;
	uint32_t m_num_vert_pairs;
	uint32_t m_next_vert_pair_index;
	uint32_t m_is_available_delay;
	
public:
	CVSkidmark& operator=();
	CVSkidmark(PI_MODEL_HANDLE model_handle, CAutoPtr<IModelContainer,int> model_container);
	CVSkidmark();
	CVSkidmark();
	void SetMarkWidth();
	void SetAlpha();
	void Reset(bool clear_old_skids);
	bool IsAvailable();
	void StartMarking();
	void StopMarking(bool fade_out);
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	void SimulationStep(MAreal time);
	void Step(MAv4ref position, MAv4ref ground_normal, MAv4 tangent);
	static uint32_t SeparateModelsRequired(/* parameters unknown */);
	static uint32_t VerticesPerModel(/* parameters unknown */);
	static EStripType PrimitiveType(/* parameters unknown */);
private:
	void SetVertPair(uint32_t index, MAv4ref Lpos, MAv4ref Rpos, MAv4ref normal, MAreal U, MAv4ref colour);
	void IncrementCounts();
	MAv4 GetSkidColour();
	void GetVertPairPositions(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent, MAv4 &Lposition, MAv4 &Rposition);
	void AddInitialQuad(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent);
	void ModifyLastQuad(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent, MAreal segment_length);
	void AddNewQuads(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent);
	void FillInDegenerate(VertPair *degen);
	void NormaliseU(MAreal &current_u, VertPair &vert_pair);
	void FadeTrailingEdge();
	void UpdateSkidModel();
};

struct SRunTimeModelInstance : SInstanceBase {
	int nNumVerticesUsed;
};

extern SRunTimeModelInstance sfx_skidmark::g_instance;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void _GLOBAL_$I$z__Projects_Driver4_Sfx_sfxSkidmarks.cppnEaaaa();

#endif // PROJECTS_DRIVER4_SFX_SFXSKIDMARKS_H
