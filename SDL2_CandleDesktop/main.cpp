#include <iostream>
#include <stdio.h>
#include <Windows.h>


#include "SDL_image.h"
#include <SDL.h>


#include "helper.h"
#include "constantValues.h"

//Screen dimension constants

int main(int argc, char* args[])
{

	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
		return -1;
	}

	int imgFlags = IMG_INIT_PNG;
	if (!(IMG_Init(imgFlags) & imgFlags))
	{
		printf("SDL_image could not initialize! IMG_Error: %s\n", IMG_GetError());
		return -1;
	}

	SDL_Window* window = SDL_CreateWindow("CANDLE LIGHT", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
		SCREEN_WIDTH, SCREEN_WIDTH, SDL_WINDOW_SHOWN);


	
	SDL_Renderer* renderer = NULL;
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

	
	SDL_Surface* spriteSurface = NULL;
	SDL_Surface* spriteSurface1 = NULL;
	SDL_Surface* spriteSurface2 = NULL;

	SDL_Surface* lightSurface = NULL;

	spriteSurface = IMG_Load("resources/candle.png");
	spriteSurface1 = IMG_Load("resources/candle1.png");
	spriteSurface2 = IMG_Load("resources/candle2.png");

	lightSurface = IMG_Load("resources/candlelight2.png");

	if (spriteSurface == NULL || lightSurface == NULL) {
		printf("Unable to load image! SDL_image Error: %s\n", IMG_GetError());
	}


	SDL_Texture* spriteTexture;
	SDL_Texture* spriteTexture1;
	SDL_Texture* spriteTexture2;

	SDL_Texture* lightTexture;

	spriteTexture = SDL_CreateTextureFromSurface(renderer, spriteSurface);
	spriteTexture1 = SDL_CreateTextureFromSurface(renderer, spriteSurface1);
	spriteTexture2 = SDL_CreateTextureFromSurface(renderer, spriteSurface2);

	lightTexture = SDL_CreateTextureFromSurface(renderer, lightSurface);


	if (spriteTexture == NULL || lightTexture == NULL)
	{
		printf("Unable to create texture! SDL Error: %s\n", SDL_GetError());
		return -1;
	}


	SDL_FreeSurface(spriteSurface);
	SDL_FreeSurface(spriteSurface1);
	SDL_FreeSurface(spriteSurface2);
	SDL_FreeSurface(lightSurface);


	SDL_SetTextureBlendMode(lightTexture, SDL_BLENDMODE_ADD);
	SDL_SetTextureAlphaMod(lightTexture, LIGHT_BRIGHTNESS);
	SDL_SetTextureColorMod(lightTexture, 240, 224, 109);

	

	SDL_Rect srcRect = { 0, 0, SPRITE_SIZE, SPRITE_SIZE };
	SDL_Rect destRect = { 0, 0, SPRITE_SIZE, SPRITE_SIZE };
	SDL_Rect lightDestRect = { 0, 0, SPRITE_SIZE, SPRITE_SIZE };
	

	Uint32 lastUpdate = 0;
	

	int currentFrame = 1;
	int currentLightOffsetX = 0;
	int currentLightOffsetY = 0;

	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
	}
	else
	{
		

			bool bRunning = true;

			SDL_Event Event;

			int mouseX, mouseY;
	

			SDL_ShowCursor(SDL_DISABLE);
			
			while (bRunning) {
				while (SDL_PollEvent(&Event)) {

					if (Event.type == SDL_MOUSEMOTION) {
						Uint32 buttons = SDL_GetMouseState(&mouseX, &mouseY);
						destRect.x = mouseX - CANDLE_SPRITE_OFFSET_X;
						destRect.y = mouseY - CANDLE_SPRITE_OFFSET_Y;
					}
					if (Event.type == SDL_QUIT) {
						bRunning = false;
					}
				}

				if (SDL_GetTicks() - lastUpdate > ANIMATION_SPEED_MS) {

					// Generate new randoms for sprite animation
					currentFrame = createRandomInt(1, 3);
					currentLightOffsetX = createRandomInt(-2, 2); 
					currentLightOffsetY = createRandomInt(-2, 2);

					
					lastUpdate = SDL_GetTicks();
				}


				lightDestRect.x = destRect.x + (destRect.w / 2) - (lightDestRect.w / 2) + currentLightOffsetX;
				lightDestRect.y = destRect.y + (destRect.h / 2) - (lightDestRect.h / 2) + currentLightOffsetY;

				SDL_RenderClear(renderer);


				switch (currentFrame) {
				case 1:
					SDL_RenderCopy(renderer, spriteTexture, &srcRect, &destRect);
					break;
				case 2:
					SDL_RenderCopy(renderer, spriteTexture1, &srcRect, &destRect);
					break;
				case 3:
					SDL_RenderCopy(renderer, spriteTexture2, &srcRect, &destRect);
					break;
				}


				SDL_RenderCopy(renderer, lightTexture, NULL, &lightDestRect);
				SDL_RenderPresent(renderer);


			}
			
			SDL_DestroyRenderer(renderer);
			SDL_DestroyTexture(spriteTexture);
			//Hack to get window to stay up
			SDL_Event e; bool quit = false; while (quit == false) { while (SDL_PollEvent(&e)) { if (e.type == SDL_QUIT) quit = true; } }
		}
		
	SDL_DestroyTexture(spriteTexture);
	SDL_DestroyTexture(spriteTexture1);
	SDL_DestroyTexture(spriteTexture2);
	SDL_DestroyTexture(lightTexture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	IMG_Quit();
	SDL_Quit();

	return 0;
	}

	



