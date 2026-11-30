#version 330 core
out vec4 FragColor;
in vec3 Normal;
in vec2 texCoord;

vec3 fogColor = vec3(1.0, 1.0, 1.0);
// in future input mesh position for lighting calculations. right now assuming one light source from vertical direction.
uniform sampler2D aTexture;

void main()
{
	vec4 texel = texture(aTexture, texCoord);
	if (texel.a == 0) {discard;} else {texel.a = 1.0;}
	// FragColor = vec4(mix(texture(aTexture, texCoord), fogColor, (gl_FragCoord.z / gl_FragCoord.w) / 35.0f), 1.0f);
	vec4 lightDir = vec4(0.0, 0.3, 0.7, 1.0);
	float intensity = max(dot(texel, lightDir), 0.0);
	FragColor = vec4(mix(vec3(0.2, 0.0, 0.5), vec3(0.8, 0.4, 0.2), intensity * 0.6), 1.0);
}