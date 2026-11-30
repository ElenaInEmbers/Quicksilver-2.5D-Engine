#include <iostream>
#include <vector>
#include <string>
#define STB_IMAGE_IMPLEMENTATION
#include "stb-image/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb-image/stb_image_write.h"


int math(std::string folder, std::string name, int xStitch, int yStitch, int width)
{
	int channels = 4;
	int fuck;
	int you;
	int asshole;
	std::vector<unsigned char*> imgIndex(xStitch * yStitch);
	// stbi_set_flip_vertically_on_load(true);
	for (int i = 0; i < xStitch * yStitch; i++)
	{
		imgIndex[i] = stbi_load(std::string(folder + name + "." + std::to_string(i) + ".png").c_str(), &fuck, &you, &asshole, 4);
		if (!imgIndex[i])
		{
			imgIndex[i] = reinterpret_cast<unsigned char*>(calloc(width * width * 4, 1));
			std::cout << "Failed to load " + std::string(folder + name + "." + std::to_string(i) + ".png") << std::endl;
		}
	}
	unsigned char* outBuffer = reinterpret_cast<unsigned char*>(calloc(width * channels * xStitch * width * yStitch, 1));
	// stbi stores data by ROW (y-axis, how images load vertically), so I have to line the data up between all elements of row 1

	for (int y = 0; y < yStitch; y++) // for every nth row
	{
		for (int row = 0; row < width; row++)
		{
			for (int x = 0; x < xStitch; x++) // for every image in the nth row
			{
				// write image data to buffer
				// write nth 
				memcpy(
					outBuffer + ((y * width + row) * (xStitch * width) + x * width) * channels,
					imgIndex[y * xStitch + x] + row * width * channels,
					width * channels
				);
			}
		}
	}
	stbi_write_png(std::string(folder + name + " atlas.png").c_str(), xStitch * width, yStitch * width, channels, reinterpret_cast<void*>(outBuffer), width * xStitch * channels);

	return 0;
}

int main()
{
	std::cout << "Enter asset folder location:" << std::endl;
	std::string assetFolder;
	std::cin >> assetFolder;
	std::cout << "Enter asset name:" << std::endl;
	std::string assetName;
	std::cin >> assetName;
	std::cout << "Amount of columns:" << std::endl;
	int xStitch;
	std::cin >> xStitch;
	std::cout << "Amount of rows:" << std::endl;
	int yStitch;
	std::cin >> yStitch;
	std::cout << "Asset width:" << std::endl;
	int width;
	std::cin >> width;
	return math(assetFolder, assetName, xStitch, yStitch,width);
}
