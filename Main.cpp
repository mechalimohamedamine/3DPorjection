	#include <iostream>
	#include<vector>
	#include"shader_loader.h"
	#include<glad/glad.h>
	#include<GLFW/glfw3.h>
	#include<glm/gtc/matrix_transform.hpp>
	#include <glm/gtc/type_ptr.hpp>

	#define sensitivity 0.17f

	//functions prototype 
 
	void setframebuffercallback(GLFWwindow*window, int w, int h);
	void mouseinput(GLFWwindow* window, double xpos, double ypos);
	void inputprocess(GLFWwindow* window);
	void MPVprocess(GLuint program,const char* name, glm::mat4 matrix);
	void MPVprocess(GLuint program, const char* name, glm::vec3 vector);
	void fragcreat(GLuint* frag, const char* source);
	void vertcreat(GLuint* vert, const char* source);
	void progcreat(GLuint* program, GLuint* vert, unsigned int* frag);
	//Shader declaration

	const char* vertexsource = loadShaderSource("vertex.vert");
	const char* fragsource = loadShaderSource("frag.frag");
	const char* lightfrag = loadShaderSource("light.frag");


	// Data decleration 

	glm::mat4 model(1.0f);
	glm::mat4 view(1.0f);
	glm::mat4 prespective(1.0f);
	glm::vec3 lightpos(1.0f, 2.0f, 0.0f);
	glm::vec3 lightcolor(1.0f, 1.0f, 1.0f);
	glm::vec3 objcolor(0.70f, 0.20f, 0.70f);

	//camera setup
  
	glm::vec3 camerapos(0.0f,1.0f,5.0f);
	glm::vec3 camerafront(0.0f,0.0f,-1.0f);
	glm::vec3 worldup(0.0f,1.0f,0.0f);

	float deltatime = 0.0f;
	float lastframe = 0.0f;
	float firstmove = 1;
	float yaw = -90.0f;
	float pitch = 0.0f;
	float  xlast = 400.0f;
	float  ylast = 300.0f;





	std::vector<float> vertices = {
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,

		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		 0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		-0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
	};



	int main() {

		// setting up opengl 

		glfwInit();
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		GLFWwindow* window;
		window = glfwCreateWindow(800, 600, "Phantom X3D", NULL, NULL);
		glfwMakeContextCurrent(window);
		gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
		glViewport(0, 0, 800, 600);
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		glfwSetFramebufferSizeCallback(window,setframebuffercallback);
		glfwSetCursorPosCallback(window,mouseinput);
		glEnable(GL_DEPTH_TEST);

		//Buffers 
	
		unsigned int vao, vbo,lightvao;

		glGenVertexArrays(1, &vao);
		glBindVertexArray(vao);
		glGenBuffers(1, &vbo);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(float), vertices.data(), GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3*sizeof(float)));
		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(1);
		// the light vao
		glGenVertexArrays(1,&lightvao);
		glBindVertexArray(lightvao);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);
	

    

		//Shaders

		unsigned int vertexshader, fragshader, lightshader, lightprog, program;

		//the vertex shader creation.

		vertcreat(&vertexshader, vertexsource);


		//..fragment shader

		fragcreat(&fragshader, fragsource);
		fragcreat(&lightshader, lightfrag);

		//..Program

		progcreat(&program, &vertexshader, &fragshader);
		glUseProgram(program);
		progcreat(&lightprog, &vertexshader, &lightshader);
	
		//checking compliation errors 

		int success;
		char infolog[512];
		glGetShaderiv(vertexshader, GL_COMPILE_STATUS, &success);

		if (!success) {
			glGetShaderInfoLog(vertexshader, 512, NULL, infolog);
			std::cout << "Vertex Shader Error: " << infolog << std::endl;
		}
		glGetShaderiv(fragshader, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(fragshader, 512, NULL, infolog);
			std::cout << "Fragment Shader Error: " << infolog << std::endl;
		}
	
		//linking errors

		glGetProgramiv(program, GL_LINK_STATUS, &success);
	
		if (!success) {
			glGetProgramInfoLog(program, 512, NULL, infolog);
			std::cout << "Linking error: " << infolog << std::endl;
		
		}

		// Transformation and unfiorm setting


		prespective = glm::perspective(glm::radians(45.00f), 800.0f/600.0f, 0.1f, 100.0f);
		view = glm::lookAt(camerapos,camerapos + camerafront, worldup);
		MPVprocess(program, "perspective", prespective);
		// light attributs

		MPVprocess(program, "light.position", lightpos);
		MPVprocess(program, "light.ambient", glm::vec3(0.1f));
		MPVprocess(program, "light.diffuse", glm::vec3(1.0f));
		MPVprocess(program, "light.specular", glm::vec3(1.0f));

		// Materiel attributs
		MPVprocess(program, "Material.ambient", glm::vec3(0.05375f, 0.05f, 0.06625f));
		MPVprocess(program, "Material.diffuse", glm::vec3(0.18275f, 0.17f, 0.22525f));
		MPVprocess(program, "Material.specular", glm::vec3(0.332741f, 0.328634f, 0.346435f));
		glUniform1f(glGetUniformLocation(program, "Material.shininess"), 0.3*128);
	// Render loop
	
		while (!glfwWindowShouldClose(window)) {
		
			glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		
			//setting up the lighing scene 
			glBindVertexArray(lightvao);
			glUseProgram(lightprog);
		
			MPVprocess(lightprog, "perspective", prespective);
			model = glm::translate(model, lightpos);
			MPVprocess(lightprog, "model", model);
			MPVprocess(lightprog, "lightcolor", lightcolor);

			inputprocess(window);
			view = glm::lookAt(camerapos, camerapos + camerafront, worldup);
			MPVprocess(lightprog, "view", view);
			glDrawArrays(GL_TRIANGLES, 0, (int)vertices.size() / 6);

		  // the universel setting
			glBindVertexArray(vao);
			glUseProgram(program);
			MPVprocess(program, "view", view);
			MPVprocess(program, "camerapos", camerapos);
			model = glm::mat4(1.0f);
			MPVprocess(program, "model", model);
			glDrawArrays(GL_TRIANGLES, 0, (int)vertices.size()/6);

			glfwSwapBuffers(window);
			glfwPollEvents();
		}

		glfwTerminate();

		free((void*)vertexsource);
		free((void*)fragsource);
		return 0;
	}





	void setframebuffercallback(GLFWwindow* window, int w, int h) {

		glViewport(0, 0, w, h);

	}
	void inputprocess(GLFWwindow* window) {
	
		float currentframe = (float)glfwGetTime();
		deltatime = currentframe - lastframe;
		lastframe = currentframe;

		float cameraspeed = 2.5f * deltatime;



		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {

			glfwSetWindowShouldClose(window, 1);

		}
		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
			camerapos += cameraspeed*camerafront;
		
		}
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
			camerapos += cameraspeed*(-camerafront);

		}
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
			camerapos += cameraspeed*glm::normalize(glm::cross(worldup,camerafront));

		}
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
			camerapos += cameraspeed*-glm::normalize(glm::cross(worldup, camerafront));

		}
	
	}
	void mouseinput(GLFWwindow* window, double xpos, double ypos) {
	
		float xoffset,yoffset;

		 if (firstmove)
		{
			xlast = xpos;
			ylast = ypos;
			firstmove = 0;
		}
	
		xoffset = xpos - xlast;
		yoffset = -1*(ypos - ylast);
		xlast = xpos;
		ylast = ypos;
		yaw += xoffset*sensitivity;
		pitch += yoffset*sensitivity;
    
		if (pitch >= 90.0f) pitch = 89.0f;
		if (pitch <= -90.0f) pitch = -89.0f;
	

		glm::vec3 direction;
		direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
		direction.y = sin(glm::radians(pitch));
		direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
		camerafront = glm::normalize(direction);
	


	}
	void MPVprocess(GLuint program,const char* name, glm::mat4 matrix) {

		glUniformMatrix4fv(glGetUniformLocation(program, name), 1, GL_FALSE, glm::value_ptr(matrix));
	}
	void MPVprocess(GLuint program, const char* name, glm::vec3 vector) {

		glUniform3fv(glGetUniformLocation(program, name),1, glm::value_ptr(vector));
	}
	void fragcreat(GLuint* frag, const char* source)
	{
		*frag = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(*frag, 1, &source, NULL);
		glCompileShader(*frag);
	}
	void vertcreat(GLuint* vert, const char* source)
	{
		*vert = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(*vert, 1, &source, NULL);
		glCompileShader(*vert);
	}

	void progcreat(GLuint* program, GLuint* vert, unsigned int* frag)
	{
		*program = glCreateProgram();
		glAttachShader(*program, *vert);
		glAttachShader(*program, *frag);
		glLinkProgram(*program);

	}


