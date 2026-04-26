#include <SDL2/SDL.h>
#include <stdio.h>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 510
void pause();

int main(int argc, char* args[]) {
  // Check for problems
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    fprintf(stderr, "could not initialize sdl2: %s\n", SDL_GetError());
    return 1;
  }

  // ---- Start ----
  
  // create window
  SDL_Window* window = NULL;

  window = SDL_CreateWindow(
			    "Batata_studio_sdl2",
			    SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
			    SCREEN_WIDTH, SCREEN_HEIGHT,
			    SDL_WINDOW_SHOWN
			    );
  if (window == NULL) {
    fprintf(stderr, "could not create window: %s\n", SDL_GetError());
    return 1;
  }

  // create screenSurface
  SDL_Surface *screenSurface = NULL;
  screenSurface = SDL_GetWindowSurface(window);
  SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 0x00, 0xAA, 0xBB));
  
  // create a lot of Surfaces
  SDL_Surface  *rectangle[510];
  SDL_Rect position[510];
  for (int i = 0; i < 510; i++)
  {
    rectangle[i] = SDL_CreateRGBSurface( SDL_SWSURFACE, 640 , 1, 32, 0, 0, 0, 0);
    if(i <= 255)
      SDL_FillRect(rectangle[i], NULL, SDL_MapRGB(rectangle[i]->format,255 - i ,255 - i,255 - i));
    else 
      SDL_FillRect(rectangle[i], NULL, SDL_MapRGB(rectangle[i]->format, i ,i ,i));

    position[i].x = 0;
    position[i].y = i;
    SDL_UpperBlit(rectangle[i], NULL, screenSurface, &position[i]);
  }
  
  // ------------------------------------

  SDL_UpdateWindowSurface(window);
  pause();
  SDL_DestroyWindow(window);
  for (int i = 0; i < 510; i++)
    SDL_FreeSurface(rectangle[i]);
  SDL_Quit();
  return 0;
}

void pause() // will pause until player hit (x)Button
{
  int cont = 1;
  SDL_Event event;
  while (cont)
  {
    SDL_WaitEvent(&event);
    switch(event.type)
    {
      case SDL_QUIT:
      cont = 0;
    }
  }

}