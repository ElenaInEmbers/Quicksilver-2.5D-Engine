#include <vector>

class

class File {

};

class FileLoader {
	inline static std::map<std::string, File> fileIndex;
public:
	FileLoader()
	{

	}
	static void access(std::string name)
	{
		if (fileIndex.find(name) != fileIndex.end())
		{

		}
	}
} fileLoader;