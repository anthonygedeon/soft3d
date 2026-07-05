#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <math.h>
#include <stdint.h>
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdlib.h>

#include "array.h"
#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "matrix.h"

#define LEN(x) (sizeof(x) / sizeof(x[0]))

triangle* triangles_to_render = NULL;

vec3 camera_position = { 0, 0, 0 };

mat4_t proj_matrix;

int previous_frame_time = 0;

bool is_running = false;

render_method render_option = RENDER_WIRE;
cull_method cull_option = CULL_BACKFACE;

vec3 get_surface_normal(vec3 a, vec3 b, vec3 c) {
	vec3 edge1 = vec3_sub(b, a);
    vec3 edge2 = vec3_sub(c, a);
    vec3 normal = vec3_cross(edge1, edge2);
    return normal;
}

void setup(void) {
	color_buffer = (uint32_t*)malloc(sizeof(uint32_t) * window_width * window_height);

	color_buffer_texture = SDL_CreateTexture(
			renderer, 
			SDL_PIXELFORMAT_ARGB8888, 
			SDL_TEXTUREACCESS_STREAMING, 
			window_width, 
			window_height
	);
	
	float fov = 1.047197; // 60deg to radians
	float aspect = (float)window_height / (float)window_width;
	float znear = 0.1;
	float zfar = 100.0;
	proj_matrix = mat4_make_perspective(fov, aspect, znear, zfar);

	// load_cube_mesh_data();

	load_obj("../assets/f22.obj");
}

void process_input(void) {
	SDL_Event event;
	SDL_PollEvent(&event);

	switch (event.type) {
		case SDL_QUIT:
			is_running = false;
			break;
		case SDL_KEYDOWN:
			switch (event.key.keysym.sym) {
				case SDLK_1:
					render_option = RENDER_WIRE_VERTEX;
					break;
				case SDLK_2:
					render_option = RENDER_WIRE;
					break;
				case SDLK_3:
					render_option = RENDER_FILL_TRIANGLE;
					break;
				case SDLK_4:
					render_option = RENDER_FILL_TRIANGLE_WIRE;
					break;
				case SDLK_c:
					cull_option = CULL_BACKFACE;
					break;
				case SDLK_d:
					cull_option = CULL_NONE;
					break;
				case SDLK_w:
					camera_position.z -= 1;
					break;
				case SDLK_s:
					camera_position.z += 1;
					break;
				case SDLK_a:
					my_mesh.rotation.y -= 0.1;
					// my_mesh.rotation.x -= 0.1;
					break;
				// case SDLK_d:
				// 	my_mesh.rotation.y += 0.1;
				// 	// my_mesh.rotation.x += 0.1;
				// 	break;
				case SDLK_ESCAPE:
					is_running = false;
					break;
			}
			break;
	}
}

int compare_depth(const void *a, const void *b) {
	triangle t1 = *((triangle*)a);
	triangle t2 = *((triangle*)b);
	return (t1.avg_depth < t2.avg_depth) - (t1.avg_depth > t2.avg_depth);
}

void update(void) {
    // Wait some time until the reach the target frame time in milliseconds
    int time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - previous_frame_time);

    // Only delay execution if we are running too fast
    if (time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME) {
        SDL_Delay(time_to_wait);
    }

    previous_frame_time = SDL_GetTicks();

    // Initialize the array of triangles to render
    triangles_to_render = NULL;

    my_mesh.rotation.x += 0.01;
    // my_mesh.rotation.y += 0.01;
    // my_mesh.rotation.z += 0.01;

	// my_mesh.scale.x += 0.002;
	// my_mesh.translation.x += 0.01;
	my_mesh.translation.z = 5;


	mat4_t scale_matrix = mat4_make_scale(my_mesh.scale.x, my_mesh.scale.y, my_mesh.scale.z);
	mat4_t translate_matrix = mat4_make_translation(my_mesh.translation.x, 
			my_mesh.translation.y, my_mesh.translation.z);

	mat4_t rotation_matrix_x = mat4_make_rotation_x(my_mesh.rotation.x);
	mat4_t rotation_matrix_y = mat4_make_rotation_y(my_mesh.rotation.y);
	mat4_t rotation_matrix_z = mat4_make_rotation_z(my_mesh.rotation.z);

    // Loop all triangle faces of our mesh
    int num_faces = array_length(my_mesh.faces);
    for (int i = 0; i < num_faces; i++) {
        face mesh_face = my_mesh.faces[i];

        vec3 face_vertices[3];
        face_vertices[0] = my_mesh.vertices[mesh_face.a - 1];
        face_vertices[1] = my_mesh.vertices[mesh_face.b - 1];
        face_vertices[2] = my_mesh.vertices[mesh_face.c - 1];

        vec4 transformed_vertices[3];

        // Loop all three vertices of this current face and apply transformations
        for (int j = 0; j < 3; j++) {
            vec4 transformed_vertex = vec4_from_vec3(face_vertices[j]);

			mat4_t world_matrix = mat4_identity();
			world_matrix = mat4_mul_mat4(scale_matrix, world_matrix);
			world_matrix = mat4_mul_mat4(rotation_matrix_x, world_matrix);
			world_matrix = mat4_mul_mat4(rotation_matrix_y, world_matrix);
			world_matrix = mat4_mul_mat4(rotation_matrix_z, world_matrix);
			world_matrix = mat4_mul_mat4(translate_matrix, world_matrix);

			transformed_vertex = mat4_mul_vec4(world_matrix, transformed_vertex);

            // Save transformed vertex in the array of transformed vertices
            transformed_vertices[j] = transformed_vertex;
        }

		if (cull_option == CULL_BACKFACE) {
			// Check backface culling
			vec3 vector_a = vec3_from_vec4(transformed_vertices[0]); /*   A   */
			vec3 vector_b = vec3_from_vec4(transformed_vertices[1]); /*  / \  */
			vec3 vector_c = vec3_from_vec4(transformed_vertices[2]); /* C---B */

			// Get the vector subtraction of B-A and C-A
			vec3 vector_ab = vec3_sub(vector_b, vector_a);
			vec3 vector_ac = vec3_sub(vector_c, vector_a);
			vec3_normalize(&vector_ab);
			vec3_normalize(&vector_ac);

			// Compute the face normal (using cross product to find perpendicular)
			vec3 normal = vec3_cross(vector_ab, vector_ac);
			vec3_normalize(&normal);

			// Find the vector between vertex A in the triangle and the camera origin
			vec3 camera_ray = vec3_sub(camera_position, vector_a);

			// Calculate how aligned the camera ray is with the face normal (using dot product)
			float dot_normal_camera = vec3_dot(normal, camera_ray);

			// Bypass the triangles that are looking away from the camera
			if (dot_normal_camera < 0) {
				continue;
			}
		}


		vec4 projected_points[3];

        // Loop all three vertices to perform projection
        for (int j = 0; j < 3; j++) {
            // Project the current vertex
            projected_points[j] = mat4_mul_vec4_project(proj_matrix, transformed_vertices[j]); 

            // Scale and translate the projected points to the middle of the screen
			projected_points[j].x *= (window_width / 2.0);
			projected_points[j].y *= (window_height / 2.0);

            projected_points[j].x += (window_width / 2.0);
            projected_points[j].y += (window_height / 2.0);
			
        }

		float avg_depth = (transformed_vertices[0].z + 
						  transformed_vertices[1].z +
						  transformed_vertices[2].z) / 3;

		triangle projected_triangle = {
			.points = {
				{ projected_points[0].x, projected_points[0].y },
				{ projected_points[1].x, projected_points[1].y },
				{ projected_points[2].x, projected_points[2].y },

			},
			.color = 0xFFFFFFFF,
			.avg_depth = avg_depth,
		};

        array_push(triangles_to_render, projected_triangle);
    }

	qsort(triangles_to_render, array_length(triangles_to_render), sizeof(triangle), compare_depth);
}

void free_resources(void) {
	array_free(my_mesh.vertices);
	array_free(my_mesh.faces);
    free(color_buffer);
}

void render(void) {
	// draw_grid();
	//
	
	for (int i = 0; i < array_length(triangles_to_render); i++) {
		triangle triangle = triangles_to_render[i];

		switch (render_option) {
		case RENDER_WIRE_VERTEX:
			draw_rect(triangle.points[0].x, triangle.points[0].y, 3, 3, 0xFFFF0000);
			draw_rect(triangle.points[1].x, triangle.points[1].y, 3, 3, 0xFFFF0000);
			draw_rect(triangle.points[2].x, triangle.points[2].y, 3, 3, 0xFFFF0000);

			draw_triangle(
				triangle.points[0].x, triangle.points[0].y, 
				triangle.points[1].x, triangle.points[1].y, 
				triangle.points[2].x, triangle.points[2].y,
				triangle.color);
			break;
		case RENDER_WIRE:
			draw_triangle(
				triangle.points[0].x, triangle.points[0].y, 
				triangle.points[1].x, triangle.points[1].y, 
				triangle.points[2].x, triangle.points[2].y,
				triangle.color);
			break;
		case RENDER_FILL_TRIANGLE:
			draw_filled_triangle(
				triangle.points[0].x, triangle.points[0].y, 
				triangle.points[1].x, triangle.points[1].y, 
				triangle.points[2].x, triangle.points[2].y,
				triangle.color);
			break;
		case RENDER_FILL_TRIANGLE_WIRE:
			draw_filled_triangle(
				triangle.points[0].x, triangle.points[0].y, 
				triangle.points[1].x, triangle.points[1].y, 
				triangle.points[2].x, triangle.points[2].y,
				triangle.color);

			draw_triangle(
				triangle.points[0].x, triangle.points[0].y, 
				triangle.points[1].x, triangle.points[1].y, 
				triangle.points[2].x, triangle.points[2].y,
				triangle.color);
			break;
		}
	}

	// draw_filled_triangle(300, 100, 50, 400, 500, 700, 0xFF00FF00);

	array_free(triangles_to_render);
	render_color_buffer();

	clear_color_buffer(0xFF000000);

	SDL_RenderPresent(renderer);
}

int main(void) {
	is_running = initialize_window();

	setup();

	while (is_running) {
		process_input();
		update();
		render();
	}
	
	destroy_window();
	free_resources();

    return 0;
}
