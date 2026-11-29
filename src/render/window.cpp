void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
	windowWidth = width;
	windowHeight = height;
}

bool firstMouse = true;

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
    /*
    if (firstMouse)
    {
		lastCursorX = xpos;
	    lastCursorY = ypos;
	    firstMouse = false; 
    }
	cursorX = xpos;
	cursorY = ypos;
	deltaX = cursorX - lastCursorX;
	deltaY = lastCursorY - cursorY;
	lastCursorX = cursorX;
	lastCursorY = cursorY;
    */
}

class Window {
public:
    GLFWwindow* windowID;
    Window(char* name)
    {
        glfwInit();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);



        windowID = glfwCreateWindow(800, 600, name, NULL, NULL);
        if (windowID == NULL)
        {
            std::cout << "Failed to create GLFW window" << std::endl;
            glfwTerminate();
        }
        glfwMakeContextCurrent(windowID);
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cout << "Failed to initialize GLAD" << std::endl;
        }
        glViewport(0, 0, 800, 600);

        glfwSetFramebufferSizeCallback(windowID, framebuffer_size_callback);
		glfwSetCursorPosCallback(windowID, cursor_position_callback);
        glfwSetInputMode(windowID, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        if (glfwRawMouseMotionSupported()) {
            glfwSetInputMode(windowID, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
        }

    }
    ~Window()
    {
        glfwTerminate();
    }
    void render()
    {
        glfwSwapBuffers(windowID);
        glfwPollEvents();
    }
};