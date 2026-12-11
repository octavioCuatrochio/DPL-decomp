	AnimatedObjectManager *object = new AnimatedObjectManager();
	object->m_free_anim_objects.m_next = &object->m_free_anim_objects;
	object->m_free_anim_objects.m_prev = &object->m_free_anim_objects;
	object->m_used_anim_objects.m_next = &object->m_used_anim_objects;
	object->m_used_anim_objects.m_prev = &object->m_used_anim_objects;
	for (int i = 0; i < 30; i++) {
		void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(object->m_free_anim_objects, object->m_anim_object[i]);
	}
	return object;
