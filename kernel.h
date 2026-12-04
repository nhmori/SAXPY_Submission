#pragma once
#ifndef KERNEL_H
#define KERNEL_H

void saxpy_c(int n, float A, float* X, float* Y, float* Z);
void saxpy_asm(int n, float A, float* X, float* Y, float* Z);

#endif