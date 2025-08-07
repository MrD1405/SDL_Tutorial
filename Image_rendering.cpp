#include <SDL3/SDL.h>
#include <iostream>
#include <cmath>
#include <chrono>



SDL_Window *gWindow=NULL;
SDL_Surface * gSurface=NULL;
SDL_Surface* gHelloWorld=NULL;


bool init(){
    bool success=true;
    if(SDL_Init(SDL_INIT_VIDEO)<0){
        std::cerr<<"SDL3 Init Error: "<<SDL_GetError()<<std::endl;
        success=false;
    }
    else{
        gWindow=SDL_CreateWindow("SDL_Tutorial", 600,800, SDL_WINDOW_ALWAYS_ON_TOP);
        if(gWindow==NULL){
            std::cerr<<"SDL3 WINDOW Creation Error"<<SDL_GetError()<<std::endl;
            success=false;
        }
        else{
            gSurface=SDL_GetWindowSurface(gWindow);
        }
    }
    return success;

}
bool loadMedia(){
    bool success=true;
    gHelloWorld=SDL_LoadBMP("resources/hello_world.bmp");
    if(gHelloWorld==NULL){
        std::cerr<<"Error Loading the Media"<<SDL_GetError()<<std::endl;
        success=false;
    }

    return success;
}

void close(){
    SDL_DestroySurface(gHelloWorld);
    gHelloWorld=NULL;
    SDL_DestroyWindow(gWindow);
    gWindow=NULL;
    SDL_Quit();

}
int main(int argc, char* argv[]) {
    // Initialize SDL3
    //Create Window
    if(!init()){
        std::cerr<<"Error in initializing"<<std::endl;
    }
    else{
        if(!loadMedia()){
            std::cout<<"Error Loading the media"<< std::endl;
        }
        else{
            SDL_BlitSurface(gHelloWorld,NULL,gSurface,NULL);
            SDL_UpdateWindowSurface(gWindow);
            SDL_Event e;
            bool quit=false;
            while(quit==false){
                while(SDL_PollEvent(&e)){
                    if(e.type==SDL_EVENT_QUIT)quit=true;
                }
            }
            close();
        }
    }
    return 0;
}
