#include <stdio.h>

#include <stdlib.h>

#include <CL/cl.h>



#define PRINT 1



int SZ = 8;

int* v;



// it's a buffer for the vector..

cl_mem bufV;



//Represents the OpenCL device.

cl_device_id device_id;



//Represents the OpenCL context.

cl_context context;



//Represents the compiled OpenCL.

cl_program program;



//Represents the specific OpenCL kernel functions.

cl_kernel kernel;



//Represents the command queue for kernel 

cl_command_queue queue;

cl_event event = NULL;



int err;



//Retrieves and returns an OpenCL device for computations.

cl_device_id create_device();



//Sets up the environment.

void setup_openCL_device_context_queue_kernel(char* filename, char* kernelname);



//Compiles the OpenCL code for the specific device.

cl_program build_program(cl_context ctx, cl_device_id dev, const char* filename);



//Sets up memory buffers for the kernel.

void setup_kernel_memory();



//Sets the kernel arguments.

void copy_kernel_args();



//Releases allocated memory.

void free_memory();



void init(int*& A, int size);

void print(int* A, int size);



int main(int argc, char** argv)

{

    if (argc > 1)

        SZ = atoi(argv[1]);



    init(v, SZ);





    //This variable defines the global size or the total number of work items and it's set to the size of the vector 'SZ'.

    size_t global[1] = { (size_t)SZ };



    //initial vector

    print(v, SZ);



    setup_openCL_device_context_queue_kernel((char*)"./vector_ops.cl", (char*)"square_magnitude");



    setup_kernel_memory();

    copy_kernel_args();



    //To enqueue commands to run a specific kernel on the device. And specifies how the kernel will be executed on the device.

    clEnqueueNDRangeKernel(queue, kernel, 1, NULL, global, NULL, 0, NULL, &event);

    clWaitForEvents(1, &event);



    //To enqueue commands to read data from a buffer object in the device memory to the host memory. it can initiate a data transfer from the device's memory back to the host's memory.

    clEnqueueReadBuffer(queue, bufV, CL_TRUE, 0, SZ * sizeof(int), &v[0], 0, NULL, NULL);



    //result vector

    print(v, SZ);



    //frees memory for device, kernel, queue, etc.

    //you will need to modify this to free your own buffers

    free_memory();

}



void init(int*& A, int size)

{

    A = (int*)malloc(sizeof(int) * size);



    for (long i = 0; i < size; i++)

    {

        A[i] = rand() % 100; // any number less than 100

    }

}



void print(int* A, int size)

{

    if (PRINT == 0)

    {

        return;

    }



    if (PRINT == 1 && size > 15)

    {

        for (long i = 0; i < 5; i++)

        {                        //rows

            printf("%d ", A[i]); // print the cell value

        }

        printf(" ..... ");

        for (long i = size - 5; i < size; i++)

        {                        //rows

            printf("%d ", A[i]); // print the cell value

        }

    }

    else

    {

        for (long i = 0; i < size; i++)

        {                        //rows

            printf("%d ", A[i]); // print the cell value

        }

    }

    printf("\n----------------------------\n");

}



void free_memory()

{

    //free the buffers

    clReleaseMemObject(bufV);



    //free opencl objects

    clReleaseKernel(kernel);

    clReleaseCommandQueue(queue);

    clReleaseProgram(program);

    clReleaseContext(context);



    free(v);

}





void copy_kernel_args()

{

    //This function sets the arguments for the OpenCL kernel, and is used to set a specific argument value for a kernel.

    clSetKernelArg(kernel, 0, sizeof(int), (void*)&SZ);

    clSetKernelArg(kernel, 1, sizeof(cl_mem), (void*)&bufV);



    if (err < 0)

    {

        perror("Couldn't create a kernel argument");

        printf("error = %d", err);

        exit(1);

    }

}



void setup_kernel_memory()

{

    //Create a buffer object in the OpenCL context memory.facilitating data transfers between the host and the device.

    //The second parameter of the clCreateBuffer is cl_mem_flags flags. Check the OpenCL documention to find out what is it's purpose and read the List of supported memory flag values 

    bufV = clCreateBuffer(context, CL_MEM_READ_WRITE, SZ * sizeof(int), NULL, NULL);



    // Copy matrices to the GPU

    clEnqueueWriteBuffer(queue, bufV, CL_TRUE, 0, SZ * sizeof(int), &v[0], 0, NULL, NULL);

}



void setup_openCL_device_context_queue_kernel(char* filename, char* kernelname)

{

    device_id = create_device();

    cl_int err;



    //Create an OpenCL context for a given device or devices.Allowing for the creation of command queues, memory buffers for that device.

    context = clCreateContext(NULL, 1, &device_id, NULL, NULL, &err);

    if (err < 0)

    {

        perror("Couldn't create a context");

        exit(1);

    }



    program = build_program(context, device_id, filename);



    //Create a command queue on a specific device,  Initializes a command queue where OpenCL commands , will be queued for a particular device.

    queue = clCreateCommandQueueWithProperties(context, device_id, 0, &err);

    if (err < 0)

    {

        perror("Couldn't create a command queue");

        exit(1);

    };





    kernel = clCreateKernel(program, kernelname, &err);

    if (err < 0)

    {

        perror("Couldn't create a kernel");

        printf("error =%d", err);

        exit(1);

    };

}



cl_program build_program(cl_context ctx, cl_device_id dev, const char* filename)

{



    cl_program program;

    FILE* program_handle;

    char* program_buffer, * program_log;

    size_t program_size, log_size;



    /* Read program file and place content into buffer */

    program_handle = fopen(filename, "r");

    if (program_handle == NULL)

    {

        perror("Couldn't find the program file");

        exit(1);

    }

    fseek(program_handle, 0, SEEK_END);

    program_size = ftell(program_handle);

    rewind(program_handle);

    program_buffer = (char*)malloc(program_size + 1);

    program_buffer[program_size] = '\0';

    fread(program_buffer, sizeof(char), program_size, program_handle);

    fclose(program_handle);



    //This function creates a new OpenCL program object for a context, and also this is the starting point for this process. 

    program = clCreateProgramWithSource(ctx, 1, (const char**)&program_buffer, &program_size, &err);



    if (err < 0)

    {

        perror("Couldn't create the program");

        exit(1);

    }

    free(program_buffer);



    // this function is to find size of log and print the output.

    clGetProgramBuildInfo(program, dev, CL_PROGRAM_BUILD_LOG, &log_size);



    program_log = (char*)malloc(log_size + 1);

    program_log[log_size] = '\0';



    clGetProgramBuildInfo(program, dev, CL_PROGRAM_BUILD_LOG,



        err = clBuildProgram(program, 0, NULL, NULL, );



    if (err < 0)

    {



        /* Find size of log and print to std output */

        clGetProgramBuildInfo(program, dev, CL_PROGRAM_BUILD_LOG,

            0, NULL, &log_size);

        program_log = (char*)malloc(log_size + 1);

        program_log[log_size] = '\0';

        clGetProgramBuildInfo(program, dev, CL_PROGRAM_BUILD_LOG,

            log_size + 1, program_log, NULL);

        printf("%s\n", program_log);

        free(program_log);

        exit(1);

    }



    return program;

}



cl_device_id create_device() {



    cl_platform_id platform;

    cl_device_id dev;

    int err;



    /* Identify a platform */

    err = clGetPlatformIDs(1, &platform, NULL);

    if (err < 0) {

        perror("Couldn't identify a platform");

        exit(1);

    }



    // Access a device

    // GPU

    err = clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 1, &dev, NULL);

    if (err == CL_DEVICE_NOT_FOUND) {

        // CPU

        printf("GPU not found\n");

        err = clGetDeviceIDs(platform, CL_DEVICE_TYPE_CPU, 1, &dev, NULL);

    }

    if (err < 0) {

        perror("Couldn't access any devices");

        exit(1);

    }



    return dev;

}