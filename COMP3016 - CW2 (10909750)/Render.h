#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <cmath>
#include "Planet.h"
#include "Shader.h"

class Render {
public:
	Render();
	~Render();

	void create_sphere();
	// this function will create the planet

	void draw_planet(Planet& planet,const glm::vec3& colour, Shader& shader, const glm::mat4& camera_view, const glm::mat4& projection);
	// this will draw the planet

private:
	GLuint vao = 0;
	GLuint vbo = 0;
	GLuint ebo = 0;
	
	unsigned int index_count = 0;
	// this will tell how many indices there are for the planet
};