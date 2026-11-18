#include <stdio.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <common/common.h>

#include "image.h"
#include "engine.h"
#include "camera.h"
#include "input.h"

#define WIDTH 640
#define HEIGHT 420

LUV_Engine engine;
LUV_Image image;
LUV_Camera camera = {0, 0, 1.0};

I return_code = 0;

I main(I argc, C **argv){
  if(argc <= 1){
	puts("usage: luview path/to/image");
	return_code = -1;
	goto done;
  }

  if(!LUV_InitEngine(&engine, "luview", WIDTH, HEIGHT)){
	return_code = -1;
	goto done;
  }

  if(!LUV_ImageFromFile(&image, &engine, argv[1])){
	return_code = -1;
	goto done;
  }

  const bool *keyboard_state = SDL_GetKeyboardState(nullptr);
  U64 last_time = SDL_GetPerformanceCounter();

  bool window_open = true;
  while(window_open){
	SDL_Event event;
	while(SDL_PollEvent(&event)){
	  switch (event.type) {
	  case SDL_EVENT_QUIT:
	    window_open = false;
	    break;
	  default:
	    break;
	  }
	}

	U64 now = SDL_GetPerformanceCounter();
	F delta_time = (F)(now - last_time) / (F)SDL_GetPerformanceFrequency();
	last_time = now;

	LUV_TakeInput(&camera, keyboard_state, delta_time);

	LUV_BeginDrawing(&engine, 0, 0, 0);
	LUV_DrawImage(&image, &engine, &camera);
	LUV_EndDrawing(&engine);
  }

done:
  LUV_FreeImage(&image);
  printf("luview exited\n");
  return return_code;
}
