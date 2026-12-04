#pragma once

#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

class Window {
public:
	Window(int width = 1000, int height = 800, const char* title = "Solar System Simulator") {
		glfwInit();
		// this initializes GLFW

		// std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
		// this prints the OpenGL version to the console

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		// this tells GLFW which version og OpenGL to use 

		window = glfwCreateWindow(width, height, title, nullptr, nullptr);
		glfwMakeContextCurrent(window);

		glewExperimental = GL_TRUE;
		glewInit();

		glViewport(0, 0, 1000, 800);

		glEnable(GL_DEPTH_TEST);
	}

	~Window() {
		glfwTerminate();
	}

	GLFWwindow* GetWindow() {
		return window;
	}

	bool ShouldClose() {
		return glfwWindowShouldClose(window);
	}

	void PollEvents() {
		glfwPollEvents();
	}

	void SwapBuffers() {
		glfwSwapBuffers(window);
	}

private:
	GLFWwindow* window;

};
