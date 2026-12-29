#pragma once
// the aim of this will be to read the ppm image i have made (cool_sun.ppm) and allow for binding 
// i will need to modify some other files to make sure it works

#include <GL/glew.h>
#include <fstream>
#include <string>
#include <vector>
#include <iostream>

class Texture {
public:
	Texture(const char* texture_path) {
		// std::ifstream texture_file(texture_path);
		// this should open the texture

		std::ifstream texture_file(texture_path, std::ios::binary);
		// apparently i need to add this onto the end to avoid corruption

		std::string image_format;

		int width, height, value_max = 0;

		// texture_file >> image_format >> width >> height >> value_max;

		texture_file >> image_format;
		std::string comment;
		std::getline(texture_file, comment);
		std::getline(texture_file, comment);
		texture_file >> width >> height >> value_max;
		// lets see if this fixes the issue

		texture_file.get();
		// this should read the info of the ppm file
		// god i hope this works  :(

		std::cout << "format: " << image_format << std::endl;
		std::cout << "width: " << width << std::endl;
		std::cout << "height: " << height << std::endl;
		std::cout << "value max: " << value_max << std::endl;
		// this is so i can test why it isn't working
		// turns out im getting a negative height

		std::vector<unsigned char> pixels(width * height * 3);
		// originally i didn't have the *3, but then i realised tht it is needed due to RGB involving 3 colours

		// texture_file.read(pixels.data(), pixels.size());
		// now i need to see how i change the type :(

		texture_file.read(reinterpret_cast<char*>(pixels.data()), pixels.size());
		// this should change it to what is needed

		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);
		// binding time

		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		// this will tell OpenGL how to align the pixels

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
		// god this requires a lot to make it work
		// i beg this works
		// hopefully it will beable to send the data to OpenGL and work

		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		// the first will focus on the horizontal wrapping, and the second will focus on the vertical wrapping

	}

	~Texture() {
		glDeleteTextures(1, &texture);
	}

	void bind_texture() {
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture);
	}

private:
	GLuint texture = 0;

};