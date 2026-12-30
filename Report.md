# COMP3016 Report (10909750)

## Introduction
For this part of the coursework, I made a Solar System simulation in C++ using OpenGL. My project renders the Sun, Mercury, Venus, Earth and the moon, and textures both the Sun and Earth. While the simulation is running, You are able to see the planets orbiting around the Sun, the moon orbiting around Earth, and move around in the OpenGL environment. The purpose of this simulation is to show how planets orbit the Sun in the Solar system. 

## Aims and objectives
To achieve this, I started out with a list of aims and objectives to help me structure and plan what I need to implement. Starting off my list, one of my objectives was to create and tell OpenGL how to render the planets, which was mentioned in my original MVP and was completed (this can be seen by how the planets appear on the screen). Following from this, another objective was to create and implement the physics that allow for the planets to orbit the Sun and for the moon to orbit Earth. 

Another objective was to apply textures to the planets, however I only applied and made the textures for the Sun and the Earth, in order to show that the project is able to render and display a texture onto an image using OpenGL. To make the project interactive, I created a camera that allows you to move around the environment using the "WASD" keys and the "Up" and "Down" keys.

## Technical design and implementation
In order to complete this project, I decided to separate the responsibilities of each feature into different header files; by doing this, I thought it would make it easier to debug due to how I then am able to recognize what issue I am facing and what file might need fixing. My project consists of a main.cpp file, 2 text files that act as the vertex and fragment shaders, and a list of different header files that focus on different parts of the program. The main.cpp file imports the header files in order to run the different required functions and ensure that they are accessible and able to be run.

First, I decided to start work on the physics and logic of the simulation, allowing the planets to orbit the Sun. This is due to how I felt more confident in working out the physics, because of my experience and knowledge of physics and maths. To make the planets move in a circular motion, I used the equations  x = rcos(theta) and z = rsin(theta) due to how they allow for the a complete circle; if they both used the same trigonometric function, they would have traveled in a straight line. These equations use the radius of its planet, and the angle in order to model its rotation around the Sun.

Using the lab materials and research, I was able to create 3D spheres to represent each of the planets. In order to create the spheres, I looked over the labs involving the drawing onto the environment and researched into VAOs, VBOs and EBOs work in OpenGL. Through this I was able to discover how spheres can be drawn using stacks and sectors, allowing me to use the created triangles to create the geometry of the planets.

After this, I focused on the implementation of shaders and rendering within the program. To make sure that the generated spheres could be properly rendered and appear on the screen, I had to create the vertex and fragment shader files that handle the positions of each vertex and the colour and textures of each planet respectively, a header file that handles the reading of the shader files, and a header file that draws and renders each planet. By separating each of the responsibilities, it made debugging much easier because I knew where to look if an error occurred. 

Concluding this section, are the files that allowed me to create a moveable camera and implement the header files into the main.cpp file. The camera was implemented to allow for the program to be interactive and uses a matrix to allow for the user to move throughout the solar system by using the "WASD" keys to travel the x-axis and z-axis, and the "Up" and "Down" arrow keys to travel the y-axis. Within the main.cpp file, the header files have been imported so that it can access the functions created within each and use them when the program is being run.

## AI usage
Throughout the course of this project, I have used AI to help me debug my code and organise my thoughts. I have used Microsoft Copilot to help me break down the tasks I have needed to do and set up plans for me to achieve in order to be successful in this coursework. This included help with deciding where to start with the project and debugging support to find any issues and their causes.

Examples of my usage have been stated in my AI Log and show how I have used AI to help support me with issues such as linker issues that stopped me from being able to create my window, and to stop my Sun from disappearing after the texture has been applied. I have used AI during this coursework to help me and assist in the debugging process, using it as an assistant to make sure that I am able to break down tasks into smaller sections. This has made my workflow more efficient and allowed me to perform higher quality research into the aspects of this project and delve deeper into the documentation of each of the used libraries.  

## Testing
To test the progress of the project, I would incrementally run the program to make sure that the features work as intended and as expected. The first and main thing to test was the rendering, due to me working on the logic first, I tested the rendering and logic behind the physics simultaneously. This test was successful and let me know that i wanted to modify the speeds of the planets so that they would complete a full rotation at different times. Alongside this due to completing the logic first, I was able to see if the moon's physics worked as intended and orbited around the Earth.

Another test I performed, was to see if the textures would work and be applied to the specific planets. To test this, I ran the program again and discovered that the Sun wouldn't appear once the texture was added. After debugging and discovering the issue, I found out that the file holding the texture ("cool_sun.ppm") had a line within the file that couldn't be read by the program and caused the dimensions to mess up. However, this was resolved by ignoring the line that said that it was made in GIMP, meaning that the texture could be properly placed onto the correct planet.

Finally to test the programs intractability, I performed a test to check if the camera moved as intended using the correct inputs. This test involved seeing if the camera would move in accordance to the inputs used, and after trying all of the applicable keys, it worked as planned. 

## Conclusion and evaluation
In conclusion, I have managed to develop a working Solar System simulation that meets the intended targets of the MVP, met one of my stretch goals (additional planets rendered), and is interactive through the use of a moveable camera. Starting with what went well in this project, I had no issues with the physics and calculations for the planets, and this was due to my background and prior knowledge of physics and how planets orbit the Sun within the Solar System. However, one area that I had many issues with, was the rendering and texturing of planets within the environment. To improve and avoid this in the future, I would do more research into how VAOs, VBOs and EBOs work. Finally, this project has taught me how 3D objects in OpenGL are formed and rendered, but also how vertex and fragment shaders function allow for object creation within an OpenGL environment. 

## References
D3Y4N (2025). The definitive guide to OpenGL VBOs, VAOs, and EBOs. [online] DEV Community. Available at: https://dev.to/deyan2306/the-definitive-guide-to-opengl-vbos-vaos-and-ebos-1j0

marklapingcao (n.d.). OpenGL sphere. [online] Scribd. Available at: https://www.scribd.com/document/1020291110/OpenGL-Sphere

learnopengl.com. (n.d.). LearnOpenGL - OpenGL. [online] Available at: https://learnopengl.com/Getting-started/OpenGL 

OpenGL SDK: GLEW (n.d.). The OpenGL extension wrangler library. [online] Opengl.org. Available at: https://www.opengl.org/sdk/libs/GLEW/

GLFW. (2026). Documentation. [online] Available at: https://www.glfw.org/documentation 

devdocs.io. (n.d.). DevDocs — C++ documentation. [online] Available at: https://devdocs.io/cpp/ 
