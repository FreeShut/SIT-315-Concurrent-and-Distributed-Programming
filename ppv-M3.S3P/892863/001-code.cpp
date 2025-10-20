// The square_magnitude is an OpenCL kernel that will be executed on an OpenCL device.
// It computes the square of each element of the input vector 'v'.
__kernel void square_magnitude(const int size,
    __global int* v) {

    // Thread identifiers
    const int globalIndex = get_global_id(0);

    //uncomment to see the index each PE works on
    printf("Kernel process index :(%d)\n ", globalIndex);

    v[globalIndex] = v[globalIndex] * v[globalIndex];
}
