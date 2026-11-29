#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;
layout (location = 4) in vec3 instancePos;
out vec3 Normal;
out vec2 texCoord;
uniform mat4 transform;
uniform mat4 projection;
uniform mat4 view;
uniform mat4 rotation;

int divide(int count, float theta)
{
   return int(floor(theta / radians(360/count)));
}

void main()
{
   vec4 meshPos = vec4(instancePos, 1.0) + view * transform * vec4(0.0, 0.0, 0.0, 1.0);
   float theta = -atan(meshPos.z, meshPos.x) + 3 * 3.141593 / 2;
   float thetaY = atan(meshPos.y, sqrt(meshPos.x * meshPos.x + meshPos.z * meshPos.z));
   int xDiv = 0;
   int yDiv;
   if (thetaY < radians(11.25) && thetaY > radians(-11.25)) {yDiv = 4; xDiv = divide(8,theta);}
   if (thetaY < radians(-11.25) && thetaY > radians(-32.5)) {yDiv = 3; xDiv = divide(8,theta);}
   if (thetaY < radians(-32.5) && thetaY > radians(-62.5)) {yDiv = 2; xDiv = divide(4,theta);}
   if (thetaY < radians(-62.5)) {yDiv = 2; xDiv = 4;}

   if (thetaY > radians(11.25) && thetaY < radians(32.5)) {yDiv = 1; xDiv = divide(8,theta);}
   if (thetaY > radians(32.5) && thetaY < radians(62.5)) {yDiv = 0; xDiv = divide(4,theta);}

   texCoord = vec2((aTexCoord.x + xDiv) / 8, (aTexCoord.y + yDiv) / 5);
   mat4 billboardRotationY = mat4(
	   vec4(1.0, 0.0, 0.0, 0.0),
	   vec4(0.0, cos(thetaY), sin(thetaY), 0.0),
	   vec4(0.0, -sin(thetaY), cos(thetaY), 0.0),
	   vec4(0.0, 0.0, 0.0, 1.0)
   );
   mat4 billboardRotation = mat4(
	   vec4(cos(theta), 0.0, -sin(theta), 0.0),
	   vec4(0.0, 1.0, 0.0, 0.0),
	   vec4(sin(theta), 0.0, cos(theta), 0.0),
	   vec4(0.0, 0.0, 0.0, 1.0)
   );
   gl_Position = projection * rotation * (vec4(instancePos, 1.0) + view * billboardRotation * billboardRotationY * transform * vec4(aPos, 1.0));
   Normal = aNormal;
}