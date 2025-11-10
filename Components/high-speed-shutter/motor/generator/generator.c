#include "generator.h"


bool gStart(generator *g, int32_t A, int32_t V, int32_t S)
{
    if (g->state_ != gNone)return false;
    if (S==0) return true;
    if (S<0){g->forward_ = false;S = -S;}
    else g->forward_ = true;

    if(A == 0)A = 1;

    g->v = g->v_ = g->n = g->n1_ = g->n2_ = 0;
    g->a_ = A;
    while (1)
    {
        g->v_ += g->a_;
        if (g->v_ <= V)
        {
            S -= 2*(g->v_);
            if (S>=0) g->n1_++;
            else
            {
                S += 2*(g->v_);
                g->v_ -= g->a_;
                break;
            }
        }
        else
        {
            g->v_ -= g->a_;
            break;
        }
    }

    if (g->n1_==0)
    {
        g->n1_ = 1;
        g->count_ = S % 2;
        if (g->count_==0) g->a_ = S/2;
        else g->a_ = S/2 + 1;
        g->r_ = 0;
        g->state_ = gRising;
    }
    else
    {
        g->n2_ = S/(g->v_)+1;
        S = (g->v_ - S%(g->v_));
        g->r_ = S/(g->n1_);
        g->count_ = S % (g->n1_);
        g->state_ = gRising;
    }
    return true;
}

int32_t gGenerate(generator *g)
{
    int32_t ret;
    switch (g->state_)
    {
    case gRising:
        if (g->n==0) g->v = g->a_ - g->r_;
        else g->v += g->a_;
        ret = g->v;
        if (g->n<g->count_) ret--;
        if (++(g->n) == g->n1_)
        {
            if (g->n2_ == 0) g->state_ = gFalling;
            else g->state_ = gFlat;
            g->n = 0;
        }
        break;

    case gFlat:
        ret = g->v_;
        if (++(g->n) == g->n2_)
        {
            g->state_ = gFalling;
            g->n = 0;
        }
        break;

    case gFalling:
        if (g->n==0) g->v = (g->n1_)*(g->a_);
        else g->v -= g->a_;
        ret = g->v;
        if (++(g->n) == g->n1_) g->state_ = gNone;
        break;
    default:
        ret = 0;
        break;
    }
    if (g->forward_) return ret;
    else return -ret;
}

void gReset(generator *g){g->state_ = gNone;}
bool gMoving(generator *g){return g->state_ != gNone;}
uint8_t gGetState(generator *g){return g->state_;}
