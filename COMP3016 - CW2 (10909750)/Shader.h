#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>

class Shader {
public:
	Shader(const char* vertex_path, const char* fragment_path);
	~Shader();

	void use();
	// this will be used to activate the shader program

	void set_vertex(const std::string& name, const glm::mat4& mat);
	// this should send the transformations to the vertex shader

	void set_colour(const std::string& name, const glm::vec3& colour);
	// this should send the colour to the fragment shader

private:
	GLuint shader_program = 0;
	std::string read_shader_file(const char* path);
	// this will read the text files
	// WHY DID THEY MAKE OPENGL4 ANNOYING  :(

	GLuint compile_shader(const std::string& source, GLenum type);
	
};