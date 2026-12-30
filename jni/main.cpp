// Экраны загрузки на весь экран для GTA SA Android 2.10 (arm64-v8a), AML.
// Идея мода "GTA:SA Fullscreen Splashes" от RusJJ; здесь своя 64-битная реализация.
#include <mod/amlmod.h>
#include <mod/logger.h>
#include <cstdint>

MYMOD(net.ooii.fullsplash, FullscreenSplash, 1.0, ooii)

static int* g_rsGlobal = nullptr;      // RsGlobal: ширина +8, высота +12
static bool g_inSplash = false;

static void (*RenderSplash_orig)() = nullptr;
static void RenderSplash_hook()
{
    g_inSplash = true;
    RenderSplash_orig();
    g_inSplash = false;
}

// RenderSplash рисует картинку с полями по бокам: подменяем прямоугольник на весь экран.
static void (*Draw_orig)(void*, const float*, const void*) = nullptr;
static void Draw_hook(void* sprite, const float* rect, const void* color)
{
    if (!g_inSplash) { Draw_orig(sprite, rect, color); return; }
    const float full[4] = { 0.0f, (float)g_rsGlobal[3], (float)g_rsGlobal[2], 0.0f };  // как в самой игре
    Draw_orig(sprite, full, color);
}

extern "C" void OnModLoad()
{
    logger->SetTag("FullscreenSplash");
    void* lib = aml->GetLibHandle("libGTASA.so");
    if (!lib) { logger->Error("libGTASA.so not found"); return; }
    g_rsGlobal   = (int*)aml->GetSym(lib, "RsGlobal");
    void* render = (void*)aml->GetSym(lib, "_ZN14CLoadingScreen12RenderSplashEv");
    void* draw   = (void*)aml->GetSym(lib, "_ZN9CSprite2d4DrawERK5CRectRK5CRGBA");
    if (!g_rsGlobal || !render || !draw) { logger->Error("symbols not found"); return; }
    aml->Hook(draw, (void*)Draw_hook, (void**)&Draw_orig);
    aml->Hook(render, (void*)RenderSplash_hook, (void**)&RenderSplash_orig);
    logger->Info("loaded");
}
