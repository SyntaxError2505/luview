#include <SDL3/SDL.h>
#include <common/common.h>

#include "input.h"
#include "camera.h"

#define MOVE_SPEED 500.0F
#define ZOOM_SPEED 1.0F
#define MIN_ZOOM 0.1F

void LUV_TakeInput(LUV_Camera *camera, const bool *keyboard_state, F delta_time){
  if(keyboard_state[SDL_SCANCODE_H]) camera->x -= MOVE_SPEED * delta_time;
  if(keyboard_state[SDL_SCANCODE_L]) camera->x += MOVE_SPEED * delta_time;
  if(keyboard_state[SDL_SCANCODE_K]) camera->y -= MOVE_SPEED * delta_time;
  if(keyboard_state[SDL_SCANCODE_J]) camera->y += MOVE_SPEED * delta_time;

  if(keyboard_state[SDL_SCANCODE_I]) camera->zoom += ZOOM_SPEED * delta_time;
  if(keyboard_state[SDL_SCANCODE_O]) camera->zoom -= ZOOM_SPEED * delta_time;

  if(camera->zoom < MIN_ZOOM) camera->zoom = MIN_ZOOM;
}
