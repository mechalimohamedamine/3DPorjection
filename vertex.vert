#version 330 core

layout (location=0) in vec3 apos;
layout (location=1) in vec3 anormal;
out vec3 normal;
out vec3 fragpos;
uniform mat4 perspective;
uniform mat4 view;
uniform mat4 model;
void main(){

normal = mat3(transpose(inverse(model))) * anormal;
fragpos = vec3(model*vec4(apos,1.0f));

gl_Position = perspective*view*model*vec4(apos,1.0f);
}

