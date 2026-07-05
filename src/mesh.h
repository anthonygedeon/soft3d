#ifndef MESH_H
#define MESH_H

#include "vector.h"
#include "triangle.h"

#define N_CUBE_VERTICES 8
#define N_CUBE_FACES (6 * 2)

extern vec3 cube_vertices[N_CUBE_VERTICES];
extern face cube_faces[N_CUBE_FACES]; 

typedef struct {
	face* faces;
	vec3* vertices;
	vec3 rotation; // euler angles
	vec3 scale;
	vec3 translation;
} mesh;

extern mesh my_mesh;

void load_cube_mesh_data(void);
void load_obj(char* filename);

#endif
