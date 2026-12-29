#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>

class Shader {
public:
	Shader(const char* vertex_path, const char* fragment_path) {
		std::string vertex_code = read_shader_file(vertex_path);
		std::string fragment_code = read_shader_file(fragment_path);
		// this will read and store the code into strings

		GLuint vertex_shader = compile_shader(vertex_code, GL_VERTEX_SHADER);
		GLuint fragment_shader = compile_shader(fragment_code, GL_FRAGMENT_SHADER);
		// compilation time

		shader_program = glCreateProgram();
		// fingers crossed this will create the shader program
		// if this doesnt work then im bashing my head against the wall

		glAttachShader(shader_program, vertex_shader);
		glAttachShader(shader_program, fragment_shader);
		glLinkProgram(shader_program);
		// this should make sure that everything is linked to the program

		glDeleteShader(vertex_shader);
		glDeleteShader(fragment_shader);
	};

	~Shader() {
		glDeleteProgram(shader_program);
	
	};
	// this is the destructor

	void use() {
		glUseProgram(shader_program);
	};
	// this will be used to activate the shader program

	void set_vertex(const std::string& name, const glm::mat4& mat) {
		GLint location = glGetUniformLocation(shader_program, name.c_str());
		glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(mat));


	};
	// this should send the transformations to the vertex shader
	// it works by finding the location of a variable in the dhader
	// then it will send the matrix to that location

	void set_colour(const std::string& name, const glm::vec3& colour) {
		GLint location = glGetUniformLocation(shader_program, name.c_str());
		glUniform3fv(location, 1, glm::value_ptr(colour));
	};
	// this should send the colour to the fragment shader
	// it basicaly does the same as the one above but for the colour


	// next i am going to create functions that will help apply the texture to the sun

	void set_bool(const std::string& name, bool value) {
		GLint location = glGetUniformLocation(shader_program, name.c_str());
		glUniform1i(location, value ? 1 : 0);
	}
	// this will basically say if a texture is being used or solid colour

	void set_int(const std::string& name, int value) {
		GLint location = glGetUniformLocation(shader_program, name.c_str());
		glUniform1i(location, value);
	}
	// this will tell the shader what to use


private:
	GLuint shader_program = 0;

	std::string read_shader_file(const char* path) {
		std::ifstream file(path);
		// this will open the shader file

		if (!file.is_open()) {

			throw std::runtime_error("Failed to open shader file");
		}
		// if the file cant be opened, then the runtime error is thrown (stdexcept)

		std::stringstream buffer;
		// this will create the stringstream to turn it into a string (sstream)

		buffer << file.rdbuf();
		return buffer.str();
	}
	// this will read the text file
	// WHY DID THEY MAKE OPENGL4 ANNOYING  :(

	GLuint compile_shader(const std::string& source, GLenum type) {
		GLuint shader = glCreateShader(type);
		// this creates the shader object

		const char* shader_source = source.c_str();
		glShaderSource(shader, 1, &shader_source, nullptr);
		// hopefully this will make it so OpenGL can read it

		glCompileShader(shader);

		GLint success = 0;

		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

		if (!success) {

			GLchar info_log[512];
			glGetShaderInfoLog(shader, 512, nullptr, info_log);
			// 512 seems like enough characters for this

			glDeleteShader(shader);


			std::string shader_type;
			if (type == GL_VERTEX_SHADER) {
				shader_type = "Vertex";
			}
			else {
				shader_type = "Fragment";
			}

			throw std::runtime_error("Failed to compile shader: " + shader_type + std::string(info_log));

			

		}
		// error time 

		return shader;
	}

};