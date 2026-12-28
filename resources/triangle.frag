#version 460 core

layout (std140) uniform  Material
{
  vec3 diffuse_color;
  float shininess;

  vec3 specular_color;
  float opacity;

  vec3 ambient_color;
  float refraction;

  vec3 emissive_color;
  float padding;

  bool has_diffuse;
  bool has_specular;
};


out vec4 FragColor;

const vec3 light_diffuse = vec3(0.5f, 0.5f, 0.5f);
const vec3 light_ambient = vec3(0.9f, 0.9f, 0.9f);
const vec3 light_specular = vec3(1.0f);

layout (location = 3) uniform vec2 iResolution;
layout (binding = 0) uniform sampler2D Tex1;
layout (binding = 1) uniform sampler2D Tex2;
layout (binding = 2) uniform sampler2D Tex3;

in vec3 ourColor;
in vec3 norm;
in vec2 ftex_coords;
in vec3 view_pos;
in vec3 frag_pos;
vec2 uv = gl_FragCoord.xy / iResolution;

void main() {

  vec4 diff_texture = texture(Tex1, ftex_coords);
  if (diff_texture.a < 0.2)
  {
    discard;
  }
  vec3 ambient = light_ambient * diff_texture.rgb;
  //diffuse
  vec3 normals = normalize(norm);
  vec3 light_dir = normalize(-vec3(0.0f, -2.0f, 0.0f));
  float diff = max(dot(normals, light_dir), 0.0);
  vec3 diffuse = light_diffuse * diff * texture(Tex1, ftex_coords).rgb;

  vec3 view_dir = normalize(view_pos - frag_pos);
  vec3 reflect_dir = reflect(-light_dir, normals);
  float spec = pow(max(dot(view_dir, reflect_dir), 0.0f), 0.5f);
  vec3 specular = light_specular * spec * texture(Tex2, ftex_coords).rgb;


  vec3 result = ambient + diffuse + specular;
  FragColor = vec4(result, diff_texture.a);
} 
