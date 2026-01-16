#include "image.h"
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <iostream>

Image::Image(const char *path)
{
	stbi_set_flip_vertically_on_load(true);
	data = stbi_load(path, &width, &height, &ch, 0);
	std::cout << "Loaded image \"" << path << "\": " << width << "x" << height << std::endl;
}

Image::~Image()
{
	stbi_image_free(data);
}
