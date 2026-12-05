#version 330

// Input fragment attributes (from fragment shader)
in vec2 fragTexCoord;
uniform sampler2D brick;

// Output fragment color
out vec4 finalColor;

void main()
{
    // interplate between two colors based on height
    finalColor = texture(brick,fragTexCoord);
}
