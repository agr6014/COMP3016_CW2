#pragma once
// the aim of this will be to read the ppm image i have made (cool_sun.ppm) and allow for binding 
// i will need to modify some other files to make sure it works

#include <GL/glew.h>
#include <fstream>
#include <string>
#include <vector>

class Texture {
public:
	Texture(const char* texture_path) {
		std::ifstream texture_file(texture_path);
		// this should open the texture

		std::string image_format;

		int width, height, value_max;

		texture_file >> image_format >> width >> height >> value_max;
		texture_file.get();
		// this should read the info of the ppm file
		// god i hope this works  :(

		std::vector<unsigned char> pixels(width * height);

		// texture_file.read(pixels.data(), pixels.size());
		// now i need to see how i change the type :(

		texture_file.read(reinterpret_cast<char*>(pixels.data()), pixels.size());
		// this should change it to what is needed

		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);
		// binding time

		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		// this will tell OpenGL how to align the pixels

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB10, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
		// god this requires a lot to make it work
		// i beg this works
		// hopefully it will beable to send the data to OpenGL and work

		glGenerateMipmap(GL_TEXTURE_2D);

		

	}


private:
	GLuint texture = 0;

};