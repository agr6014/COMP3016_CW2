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
	Render() = default;
	// this basically just means that the id is 0

	~Render() {
		// glDeleteBuffers(1, &vao);
		// im an idiot and was trying to use the wrong function :(

		glDeleteVertexArrays(1, &vao);
		glDeleteBuffers(1, &vbo);
		glDeleteBuffers(1, &ebo);
	
	};
	// destructor time (deletes the buffers)

	void create_sphere() {
		// first comes the variable declarations and vertices, then indicies, and then the OpenGL stuff 
		const unsigned int sector_count = 36;
		const unsigned int stack_count = 18;
		// these are basically how tall and wide it is

		std::vector<float> vertices;
		std::vector<unsigned int> indices;

		const float pi = 3.14159f;
		// WHY ISNT THE A JUST FUNCTION OR SOMETHING FOR PI!!!!!

		for (unsigned int i = 0; i <= stack_count; ++i) {
			float stack_angle = pi / 2 - i * (pi / stack_count);
			
			float xy = cos(stack_angle);
			float z = sin(stack_angle);
		// start with the horizontal loops
			
			for (unsigned int j = 0; j <= sector_count; ++j) {
				float sector_angle = j * (2 * pi / sector_count);
				float x = xy * cos(sector_angle);
				float y = xy * sin(sector_angle);
				
				vertices.push_back(x);
				vertices.push_back(y);
				vertices.push_back(z);
			}
			// follow up with how many points there are on each loop
		}
		// npw onto the next step



	};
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