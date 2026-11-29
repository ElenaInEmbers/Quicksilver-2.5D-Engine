#include "pipeline.cpp"

class ShaderFactory {
public:
	std::map<std::string, Shader> shaders;
	unsigned int getShader(std::string name)
	{
		if (shaders.find(name) == shaders.end())
		{
			shaders[name] = Shader(name);
		}
		return shaders[name].shaderID;
	}
}; ShaderFactory shaderFactory;

class File {

};

class FileLoader {
	inline static std::map<std::string, File> fileIndex;
public:
	static void access()
	{

	}
};

class Billboard {
	inline static unsigned int shaderID = 0;
	inline static Instancer<glm::vec3>* billboardInstancer = nullptr;
	inline static glTF* model = nullptr;
	inline static bool billboardInitialized = false;
	glm::vec3 instancePosition;
public:

	Billboard(glm::vec3 position)
	{
		if (!billboardInitialized)
		{
			shaderID = shaderFactory.getShader("billboard");
			billboardInstancer = new Instancer<glm::vec3>();
			model = new glTF("quad", shaderID);
			model->bindInstancer(billboardInstancer);
			billboardInitialized = true;
		}
		instancePosition = position;
		billboardInstancer->add(position);
	}
	~Billboard() //destructor currently makes it impossible to dynamically generate billboards, fix with ObjectFactory extension.
	{
		// billboardInstancer->remove(instancePosition);
	}
};
