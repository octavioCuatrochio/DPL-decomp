// STATUS: NOT STARTED

#ifndef PROJECTS_SHARED_ALL_SOURCE_CROSSPLATFORM_AI_AI_H
#define PROJECTS_SHARED_ALL_SOURCE_CROSSPLATFORM_AI_AI_H

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

MAq AIQuaternionFromHalfRollHalfPitchHalfYaw(float halfPitch, float halfYaw, float halfRoll);
float AIPower(float x, float y);

#endif // PROJECTS_SHARED_ALL_SOURCE_CROSSPLATFORM_AI_AI_H
