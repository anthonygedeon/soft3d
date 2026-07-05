#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "array.h"
#include "mesh.h"

#define OBJ_LINE_LENGTH 256

mesh my_mesh = {
	.vertices = NULL,
	.faces    = NULL,
	.rotation = { 0, 0, 0 },
	.scale = { 1.0, 1.0, 1.0 },
	.translation = { 0, 0, 0 },
};

vec3 cube_vertices[N_CUBE_VERTICES] = {
	{ .x = -1, .y = -1, .z = -1 },
	{ .x = -1, .y = 1,  .z = -1 },
	{ .x = 1,  .y = 1,  .z = -1 },
	{ .x = 1,  .y = -1, .z = -1 },
	{ .x = 1,  .y = 1,  .z = 1 },
	{ .x = 1,  .y = -1, .z = 1 },
	{ .x = -1, .y = 1,  .z = 1 },
	{ .x = -1, .y = -1, .z = 1 },
};

face cube_faces[N_CUBE_FACES] = {
	// front
    { .a = 1, .b = 2, .c = 3, .color = 0xFFFF0000 },
    { .a = 1, .b = 3, .c = 4, .color = 0xFFFF0000},
    // right
    { .a = 4, .b = 3, .c = 5,.color = 0xFF00FF00 },
    { .a = 4, .b = 5, .c = 6,.color = 0xFF00FF00 },
    // back
    { .a = 6, .b = 5, .c = 7,.color = 0xFF0000FF },
    { .a = 6, .b = 7, .c = 8,.color = 0xFF0000FF },
    // left
    { .a = 8, .b = 7, .c = 2,.color = 0xFFFFFF00 },
    { .a = 8, .b = 2, .c = 1,.color = 0xFFFFFF00 },
    // top
    { .a = 2, .b = 7, .c = 5,.color = 0xFFFF00FF },
    { .a = 2, .b = 5, .c = 3,.color = 0xFFFF00FF },
    // bottom
    { .a = 6, .b = 8, .c = 1,.color = 0xFF00FFFF },
    { .a = 6, .b = 1, .c = 4,.color = 0xFF00FFFF }
};


void load_cube_mesh_data(void) {
	for (int i = 0; i < N_CUBE_VERTICES; i++) {
		vec3 cube_vertex = cube_vertices[i];
		array_push(my_mesh.vertices, cube_vertex);
	}

	for (int i = 0; i < N_CUBE_FACES; i++) {
		face cube_face = cube_faces[i];
		array_push(my_mesh.faces, cube_face);
	}
}

void load_obj(char* filename) {
	FILE* file = fopen(filename, "r");
	if (!file) {
		perror("could not open file");
		printf("testing");
		// TODO: propagate issue 
	} 
	
	char line[OBJ_LINE_LENGTH];
	while (!feof(file)) {
		fgets(line, OBJ_LINE_LENGTH, file);

		char* result = strtok(line, " ");

		while (result != NULL) {
			if (strcmp(result, "v") == 0) {
				vec3 vertex;	
				char* strv = NULL; 

				int len = 0;
				float vertices[3];
				while ((strv = strtok(NULL, " "))) 
					vertices[len++] = strtof(strv, NULL);

				vertex.x = vertices[0];
				vertex.y = vertices[1];
				vertex.z = vertices[2];
				
				array_push(my_mesh.vertices, vertex);
			} else if (strcmp(result, "f") == 0) {
				face f;	
				char* strd = NULL; 

				int len = 0;
				int faces[3];
				while ((strd = strtok(NULL, " "))) {
					if (isdigit(strd[0])) {
						faces[len++] = atoi(strd);
					}
				}

				f.a = faces[0];
				f.b = faces[1];
				f.c = faces[2];

				array_push(my_mesh.faces, f);
			}

			result = strtok(NULL, " ");
		}
		
		if (*line == 'v' && *(line + 1) == ' ') {
			vec3 vertex;	
			sscanf(line+2, "%f %f %f", &vertex.x, &vertex.y, &vertex.z);
			array_push(my_mesh.vertices, vertex);
		} else if (*line == 'f' && *(line + 1) == ' ') {
			face f;	
			sscanf(line+2, "%d/%*d/%*d %d/%*d/%*d %d/%*d/%*d", &f.a, &f.b, &f.c);
			array_push(my_mesh.faces, f);
		}
	}
	
	
}
