#ifndef COMPONENTS_MOTOR_ZOOM_GENERATOR_H_
#define COMPONENTS_MOTOR_ZOOM_GENERATOR_H_

#include "stdint.h"
#include "stdbool.h"


#define gNone       0
#define gRising     1
#define gFlat       2
#define gFalling    3

typedef struct Generator
{
    int32_t v, n;
    int32_t a_, v_;
    int32_t n1_, n2_;
    int32_t r_,count_;
    bool forward_;
    uint8_t state_;

}generator;

bool gStart(generator *g, int32_t a, int32_t v, int32_t s);
int32_t gGenerate(generator *g);
void gReset(generator *g);
bool gMoving(generator *g);
uint8_t gGetState(generator *g);

#endif /* COMPONENTS_MOTOR_ZOOM_GENERATOR_H_ */
