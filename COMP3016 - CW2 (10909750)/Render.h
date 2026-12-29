#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <cmath>
#include "Planet.h"
#include "Shader.h"
#include "Texture.h"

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
				float x_for_texture = static_cast<float>(j) / sector_count;
				float y_for_texture = static_cast<float>(i) / stack_count;
				// now i have added the x and y for the texture

				vertices.push_back(x);
				vertices.push_back(y);
				vertices.push_back(z);
				vertices.push_back(x_for_texture);
				vertices.push_back(y_for_texture);

			}
			// follow up with how many points there are on each loop
		}
		// npw onto the next step

		for (unsigned int i = 0; i < stack_count; ++i) {
			// looping time (this is for the indicies)
			unsigned int k1 = i * (sector_count + 1);
			unsigned int k2 = k1 + sector_count + 1;
			// current and next loop

			for (unsigned int j = 0; j < sector_count; ++j, ++k1, ++k2) {
				// this will loop between each loop

				if (i != 0) {
					indices.push_back(k1);
					indices.push_back(k2);
					indices.push_back(k1 + 1);

				}

				if (i != (stack_count - 1)) {
					indices.push_back(k1 + 1);
					indices.push_back(k2);
					indices.push_back(k2 + 1);
				}
				// these 2 if statements will both create triangles, the second is the space between
			}
		}
		index_count = indices.size();

		glGenVertexArrays(1, &vao);
		glGenBuffers(1, &vbo);
		glGenBuffers(1, &ebo);

		glBindVertexArray(vao);

		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
		// these sections cover vao, vbo, ebo generation and binding
		// vbo covers the vertex stuff and ebo does the index stuff
		// binding works like selecting a file in a folder, just tells it what to use/store
		// https://dev.to/deyan2306/the-definitive-guide-to-opengl-vbos-vaos-and-ebos-1j0
		
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), nullptr);
		glEnableVertexAttribArray(0);

		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
		glEnableVertexAttribArray(1);

		glBindVertexArray(0);
		// first is vertex attribute location, 3 calues per vertex (x, y, z), all floats, not normalised, distance between vertices
		// this makes the location 0
		// OPENGL IS QUITE ANNOYING
	};
	// this function will create the planet

	void draw_planet(Planet& planet, const glm::vec3& colour, Shader& shader, const glm::mat4& camera_view, const glm::mat4& projection, Texture* texture = nullptr) {
		shader.use();

		glm::mat4 model = glm::mat4(1.0f);
		// this will create the matrix for the model

		model = glm::translate(model, glm::vec3(planet.get_x(), planet.get_y(), planet.get_z()));
		// this will get the planet to the correct place

		model = glm::scale(model, glm::vec3(planet.get_radius()));
		// this will use the getter to get the radius of the planet and help get its size

		shader.set_vertex("model", model);
		shader.set_vertex("camera_view", camera_view);
		shader.set_vertex("projection", projection);
		shader.set_colour("planet_colour", colour);
		// this will send all of the data to the shader

		// texture time

		if (texture != nullptr) {
			texture->bind_texture();

			shader.set_bool("texture_use", true);
			shader.set_int("texture_planet", 0);

		}
		else {
			shader.set_bool("texture_use", false);
		}


		glBindVertexArray(vao);
		// binding time :(

		glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, nullptr);
		// this part tells the program to uses triamgles, using the number of the index_count to draw the spheres

		glBindVertexArray(0);
	};
	// this will draw the planet

private:
	GLuint vao = 0;
	GLuint vbo = 0;
	GLuint ebo = 0;
	
	unsigned int index_count = 0;
	// this will tell how many indices there are for the planet
};