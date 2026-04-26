#include <SDL2/SDL.h>
#include <SDL2/SDL_surface.h>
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

  SDL_Surface *screen = NULL, *backgroundImage = NULL;
  SDL_Rect backgroundPosition;
  backgroundPosition.x = 0;
  backgroundPosition.y = 0;

  SDL_WM_SetCaption("Chargement d'images en SDL", NULL);

  /* Loading a Bitmap image in a surface */
  backgroundImage = SDL_LoadBMP("lac_en_montagne.bmp");
  /* We blit on the screen */

  SDL_BlitSurface(backgroundImage, NULL, screen, &backgroundPosition);
  pause();
  SDL_FreeSurface(backgroundImage); // We free the surface
  SDL_Quit();
  return EXIT_SUCCESS;
}

void pause() // will pause until player hit (x) Button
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