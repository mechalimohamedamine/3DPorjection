#version 330 core

struct material {
  sampler2D diffuse;
  vec3 specular;
  float shininess;
  };
struct Light {
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  vec3 position;
  };

out  vec4 fragcolor;

// light attribute
uniform Light light;
uniform material Material;

// obj attribute
in vec3 normal;
in vec3 fragpos;
in vec3 textcord;
uniform vec3 camerapos;


void main(){

vec3 lightdir = normalize(light.position - fragpos);
vec3 cameradir = normalize(camerapos-fragpos);
vec3 norm = normalize(normal);

// Ambience
vec3 ambient = light.ambient*vec3(texture(Material.diffuse,textcord));

// duffuse

float DuffuseStrenght = max(dot(lightdir,norm),0);
vec3 duffuse = DuffuseStrenght*light.diffuse*vec3(texture(Material.diffuse,textcord));

// specular 
vec3 refdir = reflect(-lightdir,norm);
float spec = pow(max(dot(cameradir,refdir),0),Material.shininess);

vec3 specular = spec*light.specular*Material.specular;

vec3 result = (ambient+duffuse+specular);
 fragcolor = vec4(result,1.0f);
}
