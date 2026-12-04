#pragma once
#include "../types.hpp"

void GenerateNoise(float *noise, float position, int size, float scale, int seed, bool use_grad);
void GenerateFractalPerlin(f32 *noise, f32 position, int size, f32 initial_scale, int octaves, int *seeds, f32 persistance);
