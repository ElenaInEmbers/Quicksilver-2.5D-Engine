#include <fstream>
#include <vector>
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "json/json.hpp"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/quaternion.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "stb-image/stb_image.h"



float rectangleVBO[] = {
	 1.0f,  1.0f, 0.0f,
	 1.0f, -1.0f, 0.0f,
	-1.0f, -1.0f, 0.0f,
	-1.0f,  1.0f, 0.0f
};

unsigned int rectangleEBO[] = {
	0, 1, 3,
	1, 2, 3
};

const char* fallbackVertexShader = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec3 aNormal;\n"
"out vec3 Normal;\n"
"uniform mat4 transform;\n"
"uniform mat4 projection;\n"
"void main()\n"
"{\n"
"   gl_Position = projection * transform * vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"   Normal = aNormal;\n"
"}\0";

const char* fallbackFragmentShader = "#version 330 core\n"
"out vec4 FragColor;\n"
"in vec3 Normal;\n"
"vec3 fogColor = vec3(1.0, 1.0, 1.0);\n"
"void main()\n"
"{\n"
"	FragColor = vec4(mix(Normal, fogColor, (gl_FragCoord.z / gl_FragCoord.w) / 35.0f), 1.0f);\n"
"}\0";

class VBO {
public:
	unsigned int VBOID;
	unsigned int length;
	VBO()
	{
		length = 0;
		glGenBuffers(1, &VBOID);
	}
	VBO(float* array, unsigned int size)
	{
		length = size;
		glGenBuffers(1, &VBOID);
		glBindBuffer(GL_ARRAY_BUFFER, VBOID);
		glBufferData(GL_ARRAY_BUFFER, size, array, GL_STATIC_DRAW);
	}
};

class EBO {
public:
	unsigned int EBOID;
	unsigned int length;
	EBO(unsigned int* array, unsigned int size)
	{
		length = size;
		glGenBuffers(1, &EBOID);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBOID);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, array, GL_STATIC_DRAW);
	}
};

class VertexShader {
public:
	unsigned int vertexShaderID;
	VertexShader()
	{
		vertexShaderID = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(vertexShaderID, 1, &fallbackVertexShader, NULL);
		glCompileShader(vertexShaderID);
		// check success, i can add infoLog later if i run into issues
		int status;
		glGetShaderiv(vertexShaderID, GL_COMPILE_STATUS, &status);
		if (!status)
		{
			std::cout << "Warning! Fallback vertex shader compilation failed!";
		}
	}
	VertexShader(const char* source)
	{
		vertexShaderID = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(vertexShaderID, 1, &source, NULL);
		glCompileShader(vertexShaderID);
		// check success, i can add infoLog later if i run into issues
		int status;
		glGetShaderiv(vertexShaderID, GL_COMPILE_STATUS, &status);
		if (!status)
		{
			std::cout << "Warning! Vertex shader compilation failed!";
		}
	}
	VertexShader(std::string name)
	{
		std::ifstream file(std::string(ASSETS_FOLDER) + "glsl/" + name + "/" + name + ".vert", std::ios::ate );
		auto size = file.tellg();
		file.seekg(0, std::ios::beg);
		std::vector<char> buffer(size);
		file.read(buffer.data(), size);
		vertexShaderID = glCreateShader(GL_VERTEX_SHADER);
		const char* source = buffer.data();
		glShaderSource(vertexShaderID, 1, &source, NULL);
		glCompileShader(vertexShaderID);
		// check success, i can add infoLog later if i run into issues
		int status;
		glGetShaderiv(vertexShaderID, GL_COMPILE_STATUS, &status);
		if (!status)
		{
			char infoLog[512];
			glGetShaderInfoLog(vertexShaderID, 512, NULL, infoLog);
			std::cout << "Warning! Vertex shader compilation failed!";
			std::cout << infoLog << std::endl;
		}
	}
};

class FragmentShader {
public:
	unsigned int fragmentShaderID;
	FragmentShader()
	{
		fragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragmentShaderID, 1, &fallbackFragmentShader, NULL);
		glCompileShader(fragmentShaderID);
		// check success, i can add infoLog later if i run into issues
		int status;
		glGetShaderiv(fragmentShaderID, GL_COMPILE_STATUS, &status);
		if (!status)
		{
			char infoLog[512];
			glGetShaderInfoLog(fragmentShaderID, 512, NULL, infoLog);
			std::cout << "Warning! Fallback fragment shader compilation failed!";
			std::cout << infoLog << std::endl;
		}
	}
	FragmentShader(const char* source)
	{
		fragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragmentShaderID, 1, &source, NULL);
		glCompileShader(fragmentShaderID);
		// check success, i can add infoLog later if i run into issues
		int status;
		glGetShaderiv(fragmentShaderID, GL_COMPILE_STATUS, &status);
		if (!status)
		{
			char infoLog[512];
			glGetShaderInfoLog(fragmentShaderID, 512, NULL, infoLog);
			std::cout << "Warning! Fragment shader compilation failed!";
			std::cout << infoLog << std::endl;
		}
	}
	FragmentShader(std::string name)
	{
		std::ifstream file(std::string(ASSETS_FOLDER) + "glsl/" + name + "/" + name + ".frag", std::ios::ate);
		auto size = file.tellg();
		file.seekg(0, std::ios::beg);
		std::vector<char> buffer(size);
		file.read(buffer.data(), size);
		fragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);
		const char* source = buffer.data();
		glShaderSource(fragmentShaderID, 1, &source, NULL);
		glCompileShader(fragmentShaderID);
		// check success, i can add infoLog later if i run into issues
		int status;
		glGetShaderiv(fragmentShaderID, GL_COMPILE_STATUS, &status);
		if (!status)
		{
			char infoLog[512];
			glGetShaderInfoLog(fragmentShaderID, 512, NULL, infoLog);
			std::cout << "Warning! Fragment shader compilation failed!";
			std::cout << infoLog << std::endl;
		}
	}
	// compiling dynamic shaders should FALLBACK to FALLBACK shader. call basic constructor in overloaded one
};

class Shader {
public:
	unsigned int shaderID;
	unsigned int fragmentID;
	unsigned int vertexID;
	Shader() 
	{
		FragmentShader fallbackFragment;
		VertexShader fallbackVertex;
		fragmentID = fallbackFragment.fragmentShaderID;
		vertexID = fallbackVertex.vertexShaderID;
		shaderID = glCreateProgram();
		this->link();
	}
	Shader(FragmentShader* fragmentShader)
	{
		VertexShader fallbackVertex;
		fragmentID = fragmentShader->fragmentShaderID;
		vertexID = fallbackVertex.vertexShaderID;
		shaderID = glCreateProgram();
		this->link();
	}
	Shader(FragmentShader* fragmentShader, VertexShader* vertexShader)
	{
		fragmentID = fragmentShader->fragmentShaderID;
		vertexID = vertexShader->vertexShaderID;
		shaderID = glCreateProgram();
		this->link();
	}
	Shader(std::string name)
	{
		FragmentShader fragmentShader(name);
		VertexShader vertexShader(name);
		fragmentID = fragmentShader.fragmentShaderID;
		vertexID = vertexShader.vertexShaderID;
		shaderID = glCreateProgram();
		this->link();
		// might want to add capacity to add two different vertex and fragment shaders here, though I suppose that can already be done inline with
		// new FragmentShader("name") and new VertexShader("name") in the constructor call.
	}
	const void link()
	{
		glAttachShader(shaderID, vertexID);
		glAttachShader(shaderID, fragmentID);
		glLinkProgram(shaderID);
		// check again
		int status;
		glGetProgramiv(shaderID, GL_LINK_STATUS, &status);
		if (!status)
		{
			std::cout << "Warning! Linking shader program failed!";
		}
	}
};

class Texture {
public:
	int width;
	int height;
	int channels;
	unsigned int texture;
	Texture(std::string name)
	{
		stbi_set_flip_vertically_on_load(true);
		unsigned char* data = stbi_load(std::string(ASSETS_FOLDER + std::string("image/") + name).c_str(), &width, &height, &channels, 0);
		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);
		// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
		
		stbi_image_free(data);
	}
	void bind()
	{
		glBindTexture(GL_TEXTURE_2D, texture);
	}
};

template <typename T>
class Instancer {
	std::vector<T> instanceData;
public:
	unsigned int count = 0;
	unsigned int VBO;
	Instancer()
	{
		glGenBuffers(1, &VBO);
	}
	void add(T instance)
	{
		instanceData.push_back(instance);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, instanceData.size() * sizeof(T), instanceData.data(), GL_DYNAMIC_DRAW);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		count++;
	}
	void remove(T instance)
	{
		instanceData.erase(std::remove(instanceData.begin(), instanceData.end(), instance), instanceData.end());
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, instanceData.size() * sizeof(T), instanceData.data(), GL_DYNAMIC_DRAW);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		count--;
	}
};

class VAO {
public:
	unsigned int VAOID;
	unsigned int length;
	unsigned int byteOffset;
	bool hasEBO;
	bool hasInstancer;
	unsigned int* instanceCount;
	glm::mat4 transform = glm::mat4(1.0f);;

	VAO()
	{
		hasEBO = false;
		hasInstancer = false;
		glGenVertexArrays(1, &VAOID);
	}
	// make this work with VBO class
	void bindVBO(unsigned int ID, unsigned int index, unsigned int size, unsigned int type, bool normalized, unsigned int stride, void* pointer)
	{
		glBindVertexArray(VAOID);
		glBindBuffer(GL_ARRAY_BUFFER, ID);
		glVertexAttribPointer(index, size, type, normalized, stride, pointer);
		glEnableVertexAttribArray(index);
		glBindVertexArray(0);
	}
	void bindEBO(unsigned int ID)
	{
		hasEBO = true;
		glBindVertexArray(VAOID);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
		glBindVertexArray(0);
	}
	void bindInstancer(Instancer<glm::vec3>* instancer, unsigned int index)
	{
		glBindVertexArray(VAOID);
		glBindBuffer(GL_ARRAY_BUFFER, instancer->VBO);
		glVertexAttribPointer(index, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
		glEnableVertexAttribArray(index);
		glVertexAttribDivisor(index, 1);
		glBindVertexArray(0);
		instanceCount = &instancer->count;
		hasInstancer = true;
	}
	void bindInstancer(Instancer<glm::mat4>* instancer, unsigned int index)
	{
		glBindVertexArray(VAOID);
		glBindBuffer(GL_ARRAY_BUFFER, instancer->VBO);
		for (unsigned int i = 0; i < 4; i++)
		{
			glVertexAttribPointer(index + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(sizeof(glm::vec4) * i));
			glEnableVertexAttribArray(index + i);
			glVertexAttribDivisor(index + i, 1);
		}
		glBindVertexArray(0);
		instanceCount = &instancer->count;
		hasInstancer = true;
	}
	void setLength(unsigned int length)
	{
		this->length = length;
	}
	// lower constructors are used only for hardcoded objects.
	VAO(VBO* VBO)
	{
		hasEBO = false;
		length = VBO->length;
		glGenVertexArrays(1, &VAOID);
		glBindVertexArray(VAOID);
		glBindBuffer(GL_ARRAY_BUFFER, VBO->VBOID);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);
	}
	VAO(VBO* VBO, EBO* EBO)
	{
		hasEBO = true;
		length = EBO->length;
		glGenVertexArrays(1, &VAOID);
		glBindVertexArray(VAOID);
		glBindBuffer(GL_ARRAY_BUFFER, VBO->VBOID);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO->EBOID);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);
		// gotta specify more push back stuff
	}
};

class Camera {
public:
	glm::vec3 position = glm::vec3(0.0f, 0.0f, 1.0f);
	glm::vec3 rotation = glm::vec3(10.0f, 0.0f, 0.0f);
	glm::mat4 rotationMatrix = glm::mat4(1.0f);
	glm::mat4 view = glm::mat4(1.0f);
	glm::mat4 perspective = glm::perspective(glm::radians(50.0f), 800.0f / 600.0f, 0.1f, 100.0f);
	Camera()
	{
		updateView();
	}
	void updateView()
	{
		perspective = glm::perspective(glm::radians(90.0f), static_cast<float>(windowWidth) / windowHeight, 0.1f, 100.0f);
		rotationMatrix = glm::mat4(1.0f);
		rotationMatrix = glm::rotate(rotationMatrix, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
		rotationMatrix = glm::rotate(rotationMatrix, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
		rotationMatrix = glm::rotate(rotationMatrix, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
		view = glm::mat4(1.0f);
		view = glm::translate(view, -position);
	}
};

class Renderable {
private:
	inline static std::vector<Renderable*> renderables;
public:
	virtual void render(Camera* camera) = 0;
	Renderable()
	{
		renderables.push_back(this);
	}
	~Renderable()
	{
		renderables.erase(std::remove(renderables.begin(), renderables.end(), this), renderables.end());
	}
	static void renderAll(Camera* camera)
	{
		for (auto& renderable : renderables)
		{
			renderable->render(camera);
		}
	}
};

class glTF : public Renderable {
public:
	unsigned int binID;
	std::vector<VAO> vertexArrays;
	unsigned int shader;
	glTF(const char* name, unsigned int shaderID)
	{
		shader = shaderID;
		std::ifstream glTFFile(std::string(ASSETS_FOLDER) + "glTF/" + std::string(name) + "/" + std::string(name) + ".glTF");
		if (!glTFFile.is_open())
		{
			std::cout << "Warning! Could not open glTF file: " << name << std::endl;
			return;
		}
		nlohmann::json json;
		glTFFile >> json;
		glTFFile.close();
		// a mesh is, in essence, a VAO. it contains vertex array elements, and index elements. 
		// load binary in ifstream
		std::ifstream binFile(std::string(ASSETS_FOLDER) + "glTF/" + std::string(name) + "/" + json["buffers"][0]["uri"].get<std::string>(), std::ios::binary);
		std::vector<unsigned char> binary(json["buffers"][0]["byteLength"].get<unsigned int>());
		binFile.read(reinterpret_cast<char*>(binary.data()), json["buffers"][0]["byteLength"].get<unsigned int>());
		binFile.close();
		glGenBuffers(1, &binID);
		glBindBuffer(GL_COPY_WRITE_BUFFER, binID);
		glBufferData(GL_COPY_WRITE_BUFFER, json["buffers"][0]["byteLength"].get<unsigned int>(), binary.data(), GL_STATIC_DRAW);
		glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
		for (auto& node : json["nodes"])
		{
			glm::mat4 transform = glm::mat4(1.0f);

			if (node.contains("rotation"))
			{
				transform = glm::mat4_cast(glm::quat(node["rotation"][3].get<float>(), node["rotation"][0].get<float>(), node["rotation"][1].get<float>(), node["rotation"][2].get<float>()));
			}
			if (node.contains("scale"))
			{
				transform = glm::scale(transform, glm::vec3(node["scale"][0].get<float>(), node["scale"][1].get<float>(), node["scale"][2].get<float>()));
			}
			if (node.contains("translation"))
			{
				transform = glm::translate(transform, glm::vec3(node["translation"][0].get<float>(), node["translation"][1].get<float>(), node["translation"][2].get<float>()));
			}
			for (auto& primitive : json["meshes"][node["mesh"].get<unsigned int>()]["primitives"])
			{
				VAO* vao = new VAO();
				vao->transform = transform;
				// create a VAO that all further VBOs will bind to. push back into vertexArrays.
				// the VAO will not fall out of scope in the vector as it has its own copy.
				// glBindVertexArray(VAOID);
				// 
				unsigned int count = 0;
				for (auto& attribute : primitive["attributes"].items())
				{
					std::string attributeName = attribute.key();
					auto& bufferView = json["bufferViews"][json["accessors"][attribute.value().get<unsigned int>()]["bufferView"].get<unsigned int>()];
					auto& accessor = json["accessors"][attribute.value().get<unsigned int>()];
					std::string type = accessor["type"].get<std::string>();

					count += accessor["count"].get<unsigned int>();

					unsigned int size;
					unsigned int shaderType;
					if (type == "VEC3") { size = 3; } else
					if (type == "VEC2") { size = 2; } else
					if (type == "SCALAR") { size = 1; }
					else
					{
						std::cout << "Warning! Unsupported accessor type: " << type << std::endl;
						continue;
					}
					if (attributeName == "POSITION") { shaderType = 0; } else
					if (attributeName == "NORMAL") { shaderType = 1; } else
					if (attributeName == "TEXCOORD_0") { shaderType = 2; }
					else
					{
						std::cout << "Warning! Unsupported attribute name: " << attributeName << std::endl;
						continue;
					}
					vao->bindVBO(binID, shaderType, size, accessor["componentType"].get<unsigned int>(), accessor.value("normalized", false), bufferView.value("byteStride", 0u), reinterpret_cast<void*>(static_cast<uintptr_t>(bufferView.value("byteOffset", 0u) + accessor.value("byteOffset", 0u))));
					// glVertexAttribPointer(index, size, type, normalized, stride, pointer);
					// proper bufferview index for each attribute 
					// accesses the correct bufferView element.
					
					// create VBO based on bufferView data.
				}
				if (primitive.contains("indices"))
				{
					auto& indexAccessor = json["accessors"][primitive["indices"].get<unsigned int>()];
					count = indexAccessor["count"].get<unsigned int>();
					vao->hasEBO = true;
					vao->bindEBO(binID);
					vao->byteOffset = json["bufferViews"][indexAccessor["bufferView"].get<unsigned int>()].value("byteOffset", 0u) + indexAccessor.value("byteOffset", 0u);
				}
				vao->setLength(count);
				vertexArrays.push_back(*vao); 
			}
			// create a VAO for each mesh, and link the vertex attributes to the buffer data.
			// these should all be VAO class members, and should be stored in vertexArrays.
			// a VBO should be used to store each attribute. only the VBO bound when calling VertexArrayAttribPointer will be used for that attribute.
			// this will require alterations to the VAO class. the new VAO class should specify the length and byte offset of its EBO
			// and should have a member function to set vertex attrib pointers for each attribute.
			// the VBOs do not need to be stored in the VAO class, as they are only used to set the vertex attrib pointers. they can be deleted after the VAO is created.
		}
	}
	void bindInstancer(Instancer<glm::vec3>* instancer)
	{
		for (auto& vao : vertexArrays)
		{
			vao.bindInstancer(instancer, 4);
		}
	}
	void render(Camera* camera)
	{
		glUseProgram(shader);
		for (auto& vao : vertexArrays)
		{
			glBindVertexArray(vao.VAOID);
			glUniformMatrix4fv(glGetUniformLocation(shader, "transform"), 1, GL_FALSE, &vao.transform[0][0]);
			glUniformMatrix4fv(glGetUniformLocation(shader, "projection"), 1, GL_FALSE, &camera->perspective[0][0]);
			glUniformMatrix4fv(glGetUniformLocation(shader, "view"), 1, GL_FALSE, &camera->view[0][0]);
			glUniformMatrix4fv(glGetUniformLocation(shader, "rotation"), 1, GL_FALSE, &camera->rotationMatrix[0][0]);
			if (vao.hasInstancer)
			{
				glDrawElementsInstanced(GL_TRIANGLES, vao.length, GL_UNSIGNED_SHORT, reinterpret_cast<void*>(static_cast<uintptr_t>(vao.byteOffset)), *vao.instanceCount);
			}
			else if (vao.hasEBO)
			{
				glDrawElements(GL_TRIANGLES, vao.length, GL_UNSIGNED_SHORT, reinterpret_cast<void*>(static_cast<uintptr_t>(vao.byteOffset)));
			}
			else
			{
				glDrawArrays(GL_TRIANGLES, 0, vao.length);
			}
			glBindVertexArray(0);
		}
	}
};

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
} shaderFactory;