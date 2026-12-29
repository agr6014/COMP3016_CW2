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


	}


private:


};