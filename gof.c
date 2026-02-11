#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>


static const int HEIGHT = 25;
static const int WIDTH = 50;
static const int SCALE = 25; 


void fill_grid(int *arr){
    for(int i = 0; i < HEIGHT * WIDTH; i++){
        if(rand() % 7 == 0)
            arr[i] = 1;
        else
            arr[i] = 0;
    }   
}

void get_state(int *arr, int *value, int pos) {
    *value = 0;

    for (int y = -1; y < 2; y++){
        for (int x = -1; x < 2; x++){
            int i = pos + y * WIDTH + x; 
            if (0 <= i && i <= WIDTH * HEIGHT)
                if (i != pos)
                    *value += arr[i];
        }
    }
}

void render_grid(int *arr, SDL_Renderer *renderer, bool *paused, TTF_Font *font){
    
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0); 

    SDL_Rect r;
    r.w = SCALE;
    r.h = SCALE;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int alive = arr[y * WIDTH + x];
            r.x = x * SCALE;
            r.y = y * SCALE;
           
            if (alive) {
                SDL_RenderFillRect(renderer, &r);
                
            }
            else {
                SDL_SetRenderDrawColor(renderer, 240, 240, 240, 0); 
                SDL_RenderDrawRect(renderer, &r);
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0); 
            }
        }
    }
    if (*paused) {  
        SDL_Color gray = {125, 125, 125, 255};
        SDL_Surface *surfaceMessage = TTF_RenderText_Solid(font, "PAUSED", gray);
        if (font == NULL)
            printf("error: %s\n", TTF_GetError());   
        SDL_Texture *message = SDL_CreateTextureFromSurface(renderer, surfaceMessage);
        
        
        SDL_Rect messageRect;
        messageRect.x = 1 * SCALE;
        messageRect.y = 1 * SCALE;
        messageRect.w = WIDTH * SCALE / 10;
        messageRect.h = HEIGHT * SCALE / 20;

        SDL_RenderCopy(renderer, message, NULL, &messageRect);

        SDL_FreeSurface(surfaceMessage);
        SDL_DestroyTexture(message);  
    }
    SDL_RenderPresent(renderer);
   
}

void paint_pixel(int *arr, SDL_Renderer *renderer, int x, int y) {
    SDL_Rect r;
    r.w = SCALE;
    r.h = SCALE;

    
    if (arr[y * WIDTH + x]){
        arr[y * WIDTH + x] = 0;
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
        SDL_RenderFillRect(renderer, &r);
        SDL_SetRenderDrawColor(renderer, 240, 240, 240, 0);
        SDL_RenderDrawRect(renderer, &r);
    }
    else {
        arr[y * WIDTH + x] = 1;
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
        SDL_RenderFillRect(renderer, &r);
    }
    
    SDL_RenderPresent(renderer);
}

void decide_next_gen(int *arr, int *temp_arr, int size){
    int state, idx;
    memcpy(temp_arr, arr, size);

    for (int y = 0; y < HEIGHT; y++){
            for (int x = 0; x < WIDTH; x++){ 
                idx = y * WIDTH + x;
                // gets the count of alive neighbors
                get_state(arr, &state, idx);

                if (state == 3 && arr[idx] == 0)
                    temp_arr[idx] = 1;
                else if (state == 2 || state == 3)
                    continue;
                else
                    if (arr[idx])
                       temp_arr[idx] = 0; 
            }
        }
    memcpy(arr, temp_arr, size);
}

int main(){
    int size = HEIGHT * WIDTH * sizeof(int);
    int *grid = malloc(size);
    int *temp_grid = malloc(size);
    srand(time(NULL));
    
    char *window_title = "Konway's Game of Life";
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow(window_title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH * SCALE, HEIGHT * SCALE, 0); // SDL_WINDOW_RESIZABLE
    SDL_SetWindowResizable(window, true);
    SDL_Event event;

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    // START PAUSED TEXT
    TTF_Init();
    TTF_Font *font = TTF_OpenFont("dogicabold.ttf", 24);
    // END PAUSED TEXT

    bool paused = true;
    int mouseX, mouseY;

    bool running = true;
    render_grid(grid, renderer, &paused, font);
    while(running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;

            if (event.type == SDL_KEYDOWN){
                paused = !paused;
            }

            if (event.type == SDL_MOUSEBUTTONDOWN && paused) {
                SDL_GetMouseState(&mouseX, &mouseY);

                mouseX = (mouseX - (mouseX % SCALE)) / SCALE;
                mouseY = (mouseY - (mouseY % SCALE)) / SCALE;
                if ((mouseX >= 0 && mouseX < WIDTH * SCALE) && (mouseY >= 0 && mouseY < HEIGHT * SCALE)) {
                    grid[mouseY * WIDTH + mouseX] = !grid[mouseY * WIDTH + mouseX];
                }

            }
        }
        if (!paused) {
            decide_next_gen(grid, temp_grid, size);
            
            render_grid(grid, renderer, &paused, font);
            
            SDL_Delay(100);
        } else {
            render_grid(grid, renderer, &paused, font);

            SDL_Delay(16);
        }
    }
    free(grid);
    free(temp_grid);
    
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
