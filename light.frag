#version 330 core
uniform vec3 lightcolor;
out vec4 frag_color;

void main() {

frag_color = vec4(lightcolor,1.0f);

}



