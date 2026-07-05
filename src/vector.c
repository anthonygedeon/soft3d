#include "vector.h"
#include <math.h>

vec4 vec4_from_vec3(vec3 v) {
	return (vec4) {
		.x = v.x,
		.y = v.y,
		.z = v.z,
		.w = 1.0
	};
}

vec3 vec3_from_vec4(vec4 v) {
	return (vec3) {
		.x = v.x,
		.y = v.y,
		.z = v.z,
	};
}

float vec2_length(vec2 v) {
	return sqrt(v.x * v.x + v.y * v.y);
}

vec2 vec2_add(vec2 a, vec2 b) {
	return (vec2){ a.x + b.x, a.y + b.y };
}

vec3 vec3_add(vec3 a, vec3 b) {
	return (vec3){ a.x + b.x, a.y + b.y, a.z + b.z };
}

vec2 vec2_sub(vec2 a, vec2 b) {
	return (vec2){ a.x - b.x, a.y - b.y };
}

vec2 vec2_mul(vec2 v, float scale) {
	return (vec2){ v.x * scale, v.y * scale };
}

vec2 vec2_div(vec2 v, float scale) {
	return (vec2){ v.x / scale, v.y / scale };
}

float vec2_dot(vec2 a, vec2 b) {
	return a.x * b.x + a.y * b.y;
}

vec3 vec3_sub(vec3 a, vec3 b) {
	return (vec3){ a.x - b.x, a.y - b.y, a.z - b.z };
}

float vec3_length(vec3 v) {
	return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

vec3 vec3_mul(vec3 v, float scale) {
	return (vec3){ v.x * scale, v.y * scale, v.z * scale };
}

vec3 vec3_div(vec3 v, float scale) {
	return (vec3){ v.x / scale, v.y / scale, v.z / scale };
}

void vec3_normalize(vec3* v) {
	float length = vec3_length(*v);
	v->x  /= length;
    v->y  /= length;
    v->z  /= length;
}

vec3 vec3_cross(vec3 a, vec3 b) {
	float nx = a.y * b.z - a.z * b.y;
	float ny = a.z * b.x - a.x * b.z;
	float nz = a.x * b.y - a.y * b.x;
	return (vec3) { nx, ny, nz };
}

float vec3_dot(vec3 a, vec3 b) {
	return a.x * b.x + a.y * b.y  + a.z * b.z;
}

vec3 vec3_rotate_x(vec3 v, float angle) {
	vec3 rotated_vector = {
		.x = v.x,
		.y = v.y * cos(angle) - v.z * sin(angle),
		.z = v.y * sin(angle) + v.z * cos(angle)
	};
	return rotated_vector;
}

vec3 vec3_rotate_y(vec3 v, float angle) {
	vec3 rotated_vector = {
		.x = v.x * cos(angle) - v.z * sin(angle),
		.y = v.y,
		.z = v.x * sin(angle) + v.z * cos(angle)
	};
	return rotated_vector;
}

vec3 vec3_rotate_z(vec3 v, float angle) {
	vec3 rotated_vector = {
		.x = v.x * cos(angle) - v.y * sin(angle),
		.y = v.x * sin(angle) + v.y * cos(angle),
		.z = v.z,
	};
	return rotated_vector;

}
