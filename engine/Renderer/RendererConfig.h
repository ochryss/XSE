#pragma once
#include "Math/Color.h"
#include "Math/Vector2.h"
#include "SDL3/SDL_render.h"

namespace xse {
    struct RendererConfig {
        bool useLogicalPresentation = false;
        Vector2i logicalSize = { 320, 180 };

        SDL_RendererLogicalPresentation presentationMode =
            SDL_LOGICAL_PRESENTATION_LETTERBOX;

        bool vsync = false;
        Color clearColor = {40, 40, 40};
    };

    struct RendererState {
        bool useLogicalPresentation = false;
        Vector2i logicalSize = { 320, 180 };

        SDL_RendererLogicalPresentation presentationMode =
            SDL_LOGICAL_PRESENTATION_LETTERBOX;

        bool vsync = false;
        Color clearColor = {40, 40, 40};
    };
}