#pragma once

namespace xse {
    struct Vertex {
        float x;
        float y;

        float r = 255.0f;
        float g = 255.0f;
        float b = 255.0f;
        float a = 255.0f;

        float u = 0.0f; // Texture X
        float v = 0.0f; // Texture Y
    };
}