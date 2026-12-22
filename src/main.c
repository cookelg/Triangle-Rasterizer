#include "display.h"
#include "vec2.h"
#include <SDL.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

bool is_running = false;

vec2_t vertices[][3] = {
    {{.x = 40, .y = 80}, {.x = 80, .y = 40}, {.x = 40, .y = 40}},
    {{.x = 35, .y = 30}, {.x = 10, .y = 25}, {.x = 5, .y = 40}},
    {{.x = 125, .y = 125}, {.x = 100, .y = 100}, {.x = 95, .y = 84}},
};

void process_input(void) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_QUIT:
            is_running = false;
            break;
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_ESCAPE)
                is_running = false;
            break;
        }
    }
}

void triangle_fill(vec2_t v0, vec2_t v1, vec2_t v2, uint32_t color) {
    // Finds the bounding box with all candidate pixels
    int x_min = fmin(fmin(v0.x, v1.x), v2.x);
    int y_min = fmin(fmin(v0.y, v1.y), v2.y);
    int x_max = fmax(fmax(v0.x, v1.x), v2.x);
    int y_max = fmax(fmax(v0.y, v1.y), v2.y);

    float area = triangle_determinate(&v0, &v1, &v2);

    if (area == 0)
        return;

    // check if the triangle is wound counterclockwise.
    if (area < 0) {
        vec2_t temp = v1;
        v1 = v2;
        v2 = temp;
        area = fabsf(area);
    }

    // loop all candidate pixels inside the bounding box
    for (int y = y_min; y <= y_max; y++) {
        for (int x = x_min; x <= x_max; x++) {
            vec2_t p = {x, y};

            float w0 = triangle_determinate(&v1, &v2, &p);
            float w1 = triangle_determinate(&v2, &v0, &p);
            float w2 = triangle_determinate(&v0, &v1, &p);

            // // barycentric coordinate from v1 to v2
            // float bary0 = triangle_determinate(&v1, &v2, &p) / area;
            //
            // // barycentric coordinate from v2 to v0
            // float bary1 = triangle_determinate(&v2, &v0, &p) / area;
            //
            // // barycentric coordinate from v0 to v1
            // float bary2 = triangle_determinate(&v0, &v1, &p) / area;

            if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                draw_pixel(x, y, color);
            }
        }
    }
}
void render(void) {
    clear_framebuffer(0xFF000000);

    for (size_t i = 0; i < sizeof(vertices) / sizeof(vertices[0]); i++) {
        vec2_t v0 = vertices[i][0];
        vec2_t v1 = vertices[i][1];
        vec2_t v2 = vertices[i][2];

        triangle_fill(v0, v1, v2, 0xFF00FF00);
    }

    render_framebuffer();
}

int main(void) {
    is_running = create_window();

    while (is_running) {
        fix_framerate();
        process_input();
        render();
    }

    destroy_window();

    return EXIT_SUCCESS;
}
