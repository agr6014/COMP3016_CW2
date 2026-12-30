# COMP3016 Report (10909750)

## Introduction
For this part of the coursework, I made a Solar System simulation in C++ using OpenGL. My project renders the Sun, Mercury, Venus, Earth and the moon, and textures both the Sun and moon. While the simulation is running, You are able to see the planets orbiting around the Sun, the moon orbiting around Earth, and move around in the OpenGL environment. The purpose of this simulation is to show how planets orbit the Sun in the Solar system. 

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


## Testing


## Conclusion and evaluation


## References

