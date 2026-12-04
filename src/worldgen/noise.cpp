#include <cmath>
#include "noise.hpp"

u32 pcg_hash(u32 input);
float SmoothStep(float f);
float NoiseGrad(f32 y1, f32 y2, f32 t);

// @param position[in] position in noise map (WIP)
// @param sample_distance[in] distance between each pseudo random value
void GenerateNoise(float *noise, float position, int size, float scale, int seed, bool use_grad) {
    float frequency = 1 / scale;
    int sample_count = ceil(float(size) * frequency) + 2;
    float *samples = new float[sample_count];

    // generate random numbers for the sample points
    for (int i = 0; i < sample_count; i++) {
        u32 unum = pcg_hash(seed + floor(position * frequency) + i);
        float num = (float(unum % 100) / 99) - 0.5;
        num *= 2;
        samples[i] = num;
    }

    float sp = floor(position * frequency) * scale;

    // interpolate between the points
    for (int i = 0; i < size; i++) {
        int bi = floor((float(position + i) - sp) * frequency);
        float bp = floor(float(position + i) * frequency) * scale;
        float t = (float(position + i) - bp) / float(scale);
        float delta = (position + float(i) - bp) * frequency;

        float dot1 = samples[bi] * delta;
        float dot2 = samples[bi + 1] * (delta - 1);

        noise[i] = Lerp(dot1, dot2, SmoothStep(t)); // lerp between the two points
        if (use_grad) {
            f32 sharpness = 1.0f / (1.0f + abs(NoiseGrad(dot1, dot2, t)));
            noise[i] *= sharpness * sharpness * sharpness;
        }
    }

    delete[] samples;
}

void GenerateFractalPerlin(f32 *noise, f32 position, int size, f32 initial_scale, int octaves, int *seeds, f32 persistance) {
    f32 scale = initial_scale;
    f32 frequency = 1 / initial_scale;
    f32 amplitude = 1;
    f32 total_amplitude = 0;

    for (int o = 0; o < octaves; o++) {
        int sample_count = ceil(f32(size) * frequency) + 2;
        f32 *samples = new f32[sample_count];

        // generate random numbers for the sample points
        for (int i = 0; i < sample_count; i++) {
            u32 unum = pcg_hash(seeds[o] + floor(position * frequency) + i);
            f32 num = (f32(unum % 100) / 99) - 0.5;
            num *= 2;
            samples[i] = num;
        }

        f32 sp = floor(position * frequency) * scale;

        // interpolate between the points
        for (int i = 0; i < size; i++) {
            int bi = floor((f32(position + i) - sp) * frequency);
            f32 bp = floor(f32(position + i) * frequency) * scale;
            f32 t = (f32(position + i) - bp) / f32(scale);
            f32 delta = (position + f32(i) - bp) * frequency;

            f32 dot1 = samples[bi] * delta;
            f32 dot2 = samples[bi + 1] * (delta - 1);

            f32 current = Lerp(dot1, dot2, SmoothStep(t)); // lerp between the two points
            f32 sharpness = 1.0f / (1.0f + abs(NoiseGrad(dot1, dot2, t)));
            current *= sharpness;
            noise[i] = ((o) ? noise[i] : 0) + current * amplitude; // amplitude is the contribution multiplier for each successive octave
        }

        delete[] samples;

        total_amplitude += amplitude;
        frequency *= 2;
        scale *= 0.5;
        amplitude *= persistance;
    }

    for (int i = 0; i < size; i++) {
        noise[i] /= total_amplitude;
    }

}

u32 pcg_hash(u32 input)
{
    u32 state = input * 747796405u + 2891336453u;
    u32 word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

float SmoothStep(float f) {
    float f3 = f * f * f;
    return 6 * (f3 * f * f) - 15 * (f3 * f) + 10 * f3;
}

// uses the derivative of smoothstep
float NoiseGrad(f32 y1, f32 y2, f32 t) {
    f32 t2 = t * t;
    return (y2 - y1) * (30 * (t2 * t * t) - 60 * (t2 * t) + 30 * t2);
}
