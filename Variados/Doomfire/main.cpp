#include <SDL3/SDL.h>
#include <iostream>

#define WIDTH 320
#define HEIGHT 200

#define SCALER 4

#define FPS_TARGET 15

#define FIRE_SPREAD_CHANCE 87

uint32_t framebuffer[WIDTH * HEIGHT];

void put_pixel(int x, int y, uint32_t color){
    if(x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT){
        return;
    }
    framebuffer[(WIDTH * y) + x] = color;
}

void clear(uint32_t color){
    for(int i=0; i<WIDTH * HEIGHT; i++){
        framebuffer[i] = color;
    }
}


using namespace std;

int main(){

    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Event event;

    const double target_frame = 1.0 / FPS_TARGET;

    if(!SDL_Init(SDL_INIT_VIDEO)){
        cout<<"SDL_Init failed "<<SDL_GetError()<<endl;
        return EXIT_FAILURE;
    }

    window = SDL_CreateWindow(
        "SDL Framebuffer", 
        WIDTH * SCALER, 
        HEIGHT * SCALER, 
        0
    );

    if(window == NULL){
        cout<<"SDL_CreateWindow failed "<<SDL_GetError()<<endl;
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(
        window,
        NULL
    );

    if(renderer == NULL){
        cout<<"SDL_CreateRenderer failed "<<SDL_GetError()<<endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }


    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_XRGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        WIDTH,
        HEIGHT
    );

    if(texture == NULL){
        cout<<"SDL_CreateTexture failed "<<SDL_GetError()<<endl;
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    uint32_t Paleta[6] = {0XFFFFFF, 0XEEDDBB, 0XEE7766, 0XDD5544, 0X992222, 0x000000};

    uint8_t Fogo[WIDTH * HEIGHT] = {5};
    for(int i=0; i<WIDTH * HEIGHT; i++){
        Fogo[i] = 5;
    }









    uint8_t is_Running = true;

    uint32_t frame = 0;
    
    while(is_Running){

        uint64_t start = SDL_GetPerformanceCounter();

        /*  Poll the events */
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_EVENT_QUIT){
                is_Running = 0;
            }
        }

        /*  Here we can manipulate our framebuffer array as we wish...  */

        for(int i=0; i<WIDTH; i++){
            Fogo[((HEIGHT-1) * WIDTH) + i] = 0;
        }

        for(int y=HEIGHT-2; y>= 0; y--){

            bool ModificouFogo = false;

            for(int x=0; x<WIDTH; x++){
                if(x == 0){
                    //Aresta esquerda
                    //TODO: Logica na aresta esquerda (2 pixeis inferiores)
                    if((Fogo[((y+1) * WIDTH) + x] == 6) && (Fogo[((y+1) * WIDTH) + x + 1] == 6)){
                        //Temperaturas em baixo ja sao minimas
                        continue;
                    }
                    else if(Fogo[((y+1) * WIDTH) + x] == 6){
                        //Somente temperatura em baixo e minima
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                        //Copia maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1];
                        }else{
                            //Esfria da maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1] + 1;
                        }
                    }
                    else if(Fogo[((y+1) * WIDTH) + x + 1] == 6){
                        //Somente temperatura a direita e minima
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                        //Copia maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x];
                        }else{
                            //Esfria da maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x] + 1;
                        }
                    }
                    else{
                        //Nenhuma das temperaturas e minima
                        
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                            //Copia maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x + 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x];
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1];
                            }
                        }
                        else{
                            //Esfria da maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x + 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x] + 1;
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1] + 1;
                            }
                        }
                    }

                    ModificouFogo = true;
                }
                else if(x == WIDTH-1){
                    //Aresta direita
                    //TODO: Logica na aresta direita (2 pixeis inferiores)
                    if((Fogo[((y+1) * WIDTH) + x] == 6) && (Fogo[((y+1) * WIDTH) + x - 1] == 6)){
                        //Temperaturas em baixo ja sao minimas
                        continue;
                    }
                    else if(Fogo[((y+1) * WIDTH) + x] == 6){
                        //Somente temperatura em baixo e minima
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                        //Copia maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1];
                        }else{
                            //Esfria da maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1] + 1;
                        }
                    }
                    else if(Fogo[((y+1) * WIDTH) + x - 1] == 6){
                        //Somente temperatura a direita e minima
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                        //Copia maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x];
                        }else{
                            //Esfria da maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x] + 1;
                        }
                    }
                    else{
                        //Nenhuma das temperaturas e minima
                        
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                            //Copia maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x - 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x];
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1];
                            }
                        }
                        else{
                            //Esfria da maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x - 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x] + 1;
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1] + 1;
                            }
                        }
                    }


                    ModificouFogo = true;
                }
                else{
                    //Centro da tela
                    //TODO: Logica no centro da tela (3 pixeis inferiores)
                    if((Fogo[((y+1) * WIDTH) + x] == 6) && (Fogo[((y+1) * WIDTH) + x + 1] == 6) && (Fogo[((y+1) * WIDTH) + x - 1] == 6)){
                        //Em baixo ja esta a temperatura minima
                        continue;
                    }
                    else if((Fogo[((y+1) * WIDTH) + x] == 6) && (Fogo[((y+1) * WIDTH) + x + 1] == 6)){
                        //Temperaturas em baixo e na direita sao minimas
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                        //Copia maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1];
                        }else{
                            //Esfria da maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1] + 1;
                        }
                    }
                    else if((Fogo[((y+1) * WIDTH) + x] == 6) && (Fogo[((y+1) * WIDTH) + x - 1] == 6)){
                        //Temperaturas em baixo e na esquerda sao minimas
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                        //Copia maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1];
                        }else{
                            //Esfria da maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1] + 1;
                        }
                    }
                    else if((Fogo[((y+1) * WIDTH) + x + 1] == 6) && (Fogo[((y+1) * WIDTH) + x - 1] == 6)){
                        //Temperaturas na direita e na esquerda sao minimas
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                        //Copia maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x];
                        }else{
                            //Esfria da maior das temperaturas de baixo
                            Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x] + 1;
                        }
                    }
                    else if(Fogo[((y+1) * WIDTH) + x - 1] == 6){
                        //Somente temperatura na esquerda e minima
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                            //Copia maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x + 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x];
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1];
                            }
                        }
                        else{
                            //Esfria da maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x + 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x] + 1;
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1] + 1;
                            }
                        }
                    }
                    else if(Fogo[((y+1) * WIDTH) + x] == 6){
                        //Somente temperatura em baixo e minima
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                            //Copia maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x - 1] >= Fogo[((y+1) * WIDTH) + x + 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1];
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1];
                            }
                        }
                        else{
                            //Esfria da maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x - 1] >= Fogo[((y+1) * WIDTH) + x + 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1] + 1;
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1] + 1;
                            }
                        }
                    }
                    else if(Fogo[((y+1) * WIDTH) + x + 1] == 6){
                        //Somente temperatura na direita e minima
                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                            //Copia maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x - 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x];
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1];
                            }
                        }
                        else{
                            //Esfria da maior das temperaturas de baixo
                            if(Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x - 1]){
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x] + 1;
                            }
                            else{
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1] + 1;
                            }
                        }
                    }
                    else{
                        //Nenhuma das temperaturas e minima

                        if((rand() % 100) < FIRE_SPREAD_CHANCE){
                            //Copia maior das temperaturas de baixo
                            if((Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x + 1]) && (Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x - 1])){
                                //Temperatura logo em baixo e a maior
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x];
                            }
                            else if(Fogo[((y+1)*WIDTH) + x + 1] >= Fogo[((y+1) * WIDTH) + x - 1]){
                                //Temperatura logo em baixo nao e maior que as demais, mas a da direita sim
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1];
                            }
                            else{
                                //Temperatura da esquerda e a maior de todas
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1];
                            }
                        }
                        else{
                            //Esfria da maior das temperaturas de baixo
                            if((Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x + 1]) && (Fogo[((y+1) * WIDTH) + x] >= Fogo[((y+1) * WIDTH) + x - 1])){
                                //Temperatura logo em baixo e a maior
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x] + 1;
                            }
                            else if(Fogo[((y+1)*WIDTH) + x + 1] >= Fogo[((y+1) * WIDTH) + x - 1]){
                                //Temperatura logo em baixo nao e maior que as demais, mas a da direita sim
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x + 1] + 1;
                            }
                            else{
                                //Temperatura da esquerda e a maior de todas
                                Fogo[(y * WIDTH) + x] = Fogo[((y+1) * WIDTH) + x - 1] + 1;
                            }
                        }
                    }
                    
                    ModificouFogo = true;
                }
            }
            if(!ModificouFogo){
                //Nao foi modificada nenhuma temperatura, nao faz sentido checar mais acima
                break;
            }
        }

        clear(0x000000);

        for(int y=0; y<HEIGHT; y++){
            for(int x=0; x<WIDTH; x++){
                put_pixel(x, y, Paleta[Fogo[(y*WIDTH) + x]]);
            }
        }



        








        /*  Copy the contents of the framebuffer to the texture */
        SDL_UpdateTexture(
            texture,
            NULL,
            framebuffer,
            WIDTH * sizeof(uint32_t) //pitch: Width of the image/texture in bytes
        );

        /*  Display the window and the renderer   */
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);

        uint64_t end = SDL_GetPerformanceCounter();

        double elapsed = (double)(end-start) / (double)SDL_GetPerformanceFrequency();

        //Cap the framerate to FPS_TARGET FPS
        if(elapsed < target_frame){
            SDL_Delay((target_frame - elapsed) * 1000.0); //Sleep untill we reach the target for FPS_TARGET FPS
        }

        frame += 1;
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return EXIT_SUCCESS; 
}