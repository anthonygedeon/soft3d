#ifndef VECTOR_H
#define VECTOR_H

typedef struct {
	float x;
	float y;
} vec2;

typedef struct {
	float x;
	float y; 
	float z;
} vec3;

typedef struct {
	float x;
	float y; 
	float z;
	float w;
} vec4;

vec3 vec3_rotate_x(vec3 v, float angle);
vec3 vec3_rotate_y(vec3 v, float angle);
vec3 vec3_rotate_z(vec3 v, float angle);

float vec2_length(vec2 v);
vec2 vec2_add(vec2 a, vec2 b);
vec2 vec2_sub(vec2 a, vec2 b);
vec2 vec2_mul(vec2 v, float scale);
vec2 vec2_div(vec2 v, float scale);
vec2 vec2_cross(vec2 a, vec2 b);
float vec2_dot(vec2 a, vec2 b);

float vec3_length(vec3 v);
vec3 vec3_add(vec3 a, vec3 b);
vec3 vec3_sub(vec3 a, vec3 b);
vec3 vec3_mul(vec3 v, float scale);
vec3 vec3_div(vec3 v, float scale);
vec3 vec3_cross(vec3 a, vec3 b);
float vec3_dot(vec3 a, vec3 b);
void vec3_normalize(vec3* v);

vec4 vec4_from_vec3(vec3 v);
vec3 vec3_from_vec4(vec4 v);

// float vec4_length(vec4 v);
// vec4 vec4_add(vec4 a, vec4 b);
// vec4 vec4_sub(vec4 a, vec4 b);
// vec4 vec4_mul(vec4 v, float scale);
// vec4 vec4_div(vec4 v, float scale);
// vec4 vec4_cross(vec4 a, vec4 b);
// float vec4_dot(vec4 a, vec4 b);

#endif
