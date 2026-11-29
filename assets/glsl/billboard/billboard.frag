#version 330 core
out vec4 FragColor;
in vec3 Normal;
in vec2 texCoord;

vec3 fogColor = vec3(1.0, 1.0, 1.0);

uniform sampler2D aTexture;

void main()
{
	vec4 texel = texture(aTexture, texCoord);
	if (texel.a < 0.1) {discard;}
	// FragColor = vec4(mix(texture(aTexture, texCoord), fogColor, (gl_FragCoord.z / gl_FragCoord.w) / 35.0f), 1.0f);
	FragColor = texel;
}