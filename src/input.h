#ifndef LUVIEW_INPUT_H
#define LUVIEW_INPUT_H

#include <common/common.h>
#include <SDL3/SDL.h>

#include "camera.h"

// move the camera with hjkl and zoom with o (out) and i (in)
void LUV_TakeInput(LUV_Camera *camera, const bool *keyboard_state, F delta_time);

#endif
