#pragma once

class Image {
public:
	unsigned char* data;
	int width;
	int height;
	int ch;

	Image(const char* path);
	~Image();
};