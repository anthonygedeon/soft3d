#include "display.h"

SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;
uint32_t* color_buffer = NULL;
SDL_Texture* color_buffer_texture = NULL;
int window_width = 800;
int window_height = 600;

#define MAX(a, b) (a >= b ? a : b)

void draw_pixel(int x, int y, uint32_t color) {
	if (x >= 0 && x < window_width && y >= 0 && y < window_height) {
		color_buffer[(window_width * y) + x] = color;
	}
}

bool initialize_window(void) {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        fprintf(stderr, "Error initializing SDL.\n");
        return false;
    }

    // Set width and height of the SDL window with the max screen resolution
    // SDL_DisplayMode display_mode;
    // SDL_GetCurrentDisplayMode(0, &display_mode);
    // window_width = display_mode.w;
    // window_height = display_mode.h;

    // Create a SDL Window
    window = SDL_CreateWindow(
        NULL,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        window_width,
        window_height,
        SDL_WINDOW_BORDERLESS
    );
    if (!window) {
        fprintf(stderr, "Error creating SDL window.\n");
        return false;
    }

    // Create a SDL renderer
    renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) {
        fprintf(stderr, "Error creating SDL renderer.\n");
        return false;
    }

    return true;
}

/// Draws a line between (x1, y1) and (x2, y2) using the Digital Differential Analyzer (DDA) algorithm.
/// This method interpolates points along a straight path by calculating small step sizes.
///
/// The function calculates the difference between the starting and ending coordinates, 
/// determines the number of steps based on the larger absolute difference (dx or dy), 
/// and iterates through the required steps, plotting pixels along the computed path.
///
/// Conceptually, the algorithm works as follows:
///
/// Suppose we want to draw a line from (2,2) to (10,6):
///
/// (x1, y1) = (2,2)       (x2, y2) = (10,6)
///
///      1 2 3 4 5 6 7 8 9
///    1 · · · · · · · · ·
///    2 ●───────────● · ·
///    3 · ● · · · · · · ·
///    4 · · ● · · · · · ·
///    5 · · · ● · · · · ·
///    6 · · · · ●───────●
///
/// The algorithm steps through floating-point x and y values, rounding them to 
/// the nearest integer pixel to approximate the line.
///
void draw_line(int x0, int y0, int x1, int y1, uint32_t color) {
	int dx = x1 - x0;
	int dy = y1 - y0;	

	// responsible for determining how many "steps" to take for either axis
	float steps = MAX(abs(dx), abs(dy)); 
	
	/// Compute the incremental step size for x and y as floating-point values.
	float x_inc = dx / (float)steps;
	float y_inc = dy / (float)steps;
	
	float x = x0;
	float y = y0;
	for (int step = 0; step < steps; step++) {
		draw_pixel(round(x), round(y), color);
		x += x_inc;
		y += y_inc;
	}
}

void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
	draw_line(x0, y0, x1, y1, color);
	draw_line(x2, y2, x1, y1, color);
	draw_line(x0, y0, x2, y2, color);
}

void draw_grid(void) {
    for (int y = 0; y < window_height; y += 10) {
        for (int x = 0; x < window_width; x += 10) {
			draw_pixel(x, y, 0xFF444444);
        }
    }
}

void draw_rect(int x, int y, int width, int height, uint32_t color) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            int current_x = x + i;
            int current_y = y + j;
			draw_pixel(current_x, current_y, color);
        }
    }
}

void render_color_buffer(void) {
    SDL_UpdateTexture(
        color_buffer_texture,
        NULL,
        color_buffer,
        (int)(window_width * sizeof(uint32_t))
    );
    SDL_RenderCopy(renderer, color_buffer_texture, NULL, NULL);
}

void clear_color_buffer(uint32_t color) {
    for (int y = 0; y < window_height; y++) {
        for (int x = 0; x < window_width; x++) {
            color_buffer[(window_width * y) + x] = color;
        }
    }
}

void destroy_window(void) {
    free(color_buffer);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
