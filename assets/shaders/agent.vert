#version 430 core
layout(location = 0) in vec2 vPos;

uniform mat4 projection;

void main(void) {
    vec2 worldPosition = vec2(0.0f, 0.0f) + vPos;
    gl_Position = projection * vec4(worldPosition, 0.0, 1.0);
}