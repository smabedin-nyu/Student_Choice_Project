#version 330

const float RED_LUM_CONSTANT = 0.2126;
const float GREEN_LUM_CONSTANT = 0.7152;
const float BLUE_LUM_CONSTANT = 0.0722;

uniform sampler2D texture0;
uniform vec2 lightPosition;

uniform int playerDead;
uniform float deathProgress;

in vec2 fragTexCoord;
in vec2 fragPosition;

out vec4 finalColor;

const float LINEAR_TERM = 0.00003;
const float QUADRATIC_TERM = 0.00003;
const float MIN_BRIGHTNESS = 0.05;

float attenuate(
    float distance,
    float linearTerm,
    float quadraticTerm
)
{
    float attenuation = 1.0 / (
        1.0 +
        linearTerm * distance +
        quadraticTerm * distance * distance
    );

    return max(attenuation, MIN_BRIGHTNESS);
}

void main()
{
    float dist = distance(
        lightPosition,
        fragPosition
    );

    float brightness = attenuate(
        dist,
        LINEAR_TERM,
        QUADRATIC_TERM
    );

    if(playerDead == 1)
    {
        float progress = clamp(
            deathProgress, 0.0, 1.0
        );

        float remaining = 1.0 - progress;

        float radiusScale = max(
            remaining, 0.01
        );

        brightness = attenuate(
            dist / radiusScale,
            LINEAR_TERM,
            QUADRATIC_TERM
        );

        brightness *= remaining;
    }

    vec4 color = texture(
        texture0,
        fragTexCoord
    );

    finalColor = vec4(
        color.rgb * brightness,
        color.a
    );
}