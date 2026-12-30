#define SDL_MAIN_HANDLED

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <windows.h>

SDL_Window* window = nullptr;
SDL_Renderer* renderer = nullptr;
int imgFlags = IMG_INIT_AVIF | IMG_INIT_PNG | IMG_INIT_JPG | IMG_INIT_WEBP;

void msgbox(LPCSTR msg, UINT type = MB_ICONERROR)
{
    MessageBoxA(NULL, "PS", msg, type);
}

void cleanup(){
    if(renderer)
    {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if(window)
    {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    IMG_Quit();
    SDL_Quit();
}

class Image
{
    private:
    SDL_Surface* image = nullptr;
    SDL_Texture* tex = nullptr;

    public:
    bool Load(const char* filepath)
    {
        Unload();

        image = IMG_Load(filepath);
        if(!image)
        {
            msgbox(IMG_GetError());
            return false;
        }

        tex = SDL_CreateTextureFromSurface(renderer, image);
        SDL_FreeSurface(image);
        image = nullptr;
        if(!tex)
        {
            msgbox(IMG_GetError());
            return false;
        }

        return true;
    }

    void Draw()
    {
        if(!tex) return;
    
        int imgW, imgH;
        SDL_QueryTexture(tex, nullptr, nullptr, &imgW, &imgH);
    
        int winW, winH;
        SDL_GetRendererOutputSize(renderer, &winW, &winH);
    
        float scaleX = (float)winW / imgW;
        float scaleY = (float)winH / imgH;
    
        float scale = (scaleX < scaleY) ? scaleX : scaleY;
    
        int dstW = (int)(imgW * scale);
        int dstH = (int)(imgH * scale);
    
        SDL_Rect destination = {
            (winW - dstW) / 2,
            (winH - dstH) / 2,
            dstW,
            dstH
        };
    
        SDL_RenderCopy(renderer, tex, nullptr, &destination);
    }

    void Unload()
    {
        if(image)
        {
            SDL_FreeSurface(image);
            image = nullptr;
        }
        if(tex)
        {
            SDL_DestroyTexture(tex);
            tex = nullptr;
        }
    }

    ~Image()
    {
        Unload();
    }
};

struct Engine
{
    void run(const char* name, int width, int height, const char* filepath)
    {
        SDL_SetMainReady();
        if(SDL_Init(SDL_INIT_VIDEO) < 0)
        {
            msgbox(SDL_GetError());
            return;
        }

        if((IMG_Init(imgFlags) & imgFlags) != imgFlags)
        {
            msgbox(IMG_GetError());
            SDL_Quit();
            return;
        }

        window = SDL_CreateWindow(name, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_RESIZABLE);
        if(!window)
        {
            cleanup();
            return;
        }

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if(!renderer)
        {
            cleanup();
            return;
        }

        Image image;
        image.Load(filepath);

        SDL_Event event; bool quit = false;
        while(!quit)
        {
            while(SDL_PollEvent(&event)) if(event.type == SDL_QUIT) quit = true;

            SDL_RenderClear(renderer);

            image.Draw();

            SDL_RenderPresent(renderer);
        }

        image.Unload();
        cleanup();
    }
};
Engine engine;

int main(int argc, char* argv[])
{
    if(argc < 2)
    {
        return -1;
    }
    const char* imagepath = argv[1];

    engine.run("Photo Viewer", 800, 600, imagepath);

    return 0;
}