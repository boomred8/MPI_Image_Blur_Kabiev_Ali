// Minimal declarations for the installed Open MPI 5 C ABI.
// Only needed in the test container, which lacks the development headers.
// On a regular machine use the official mpi.h supplied by libopenmpi-dev.
#pragma once
extern "C" {
struct ompi_communicator_t; struct ompi_datatype_t; struct ompi_op_t;
using MPI_Comm=ompi_communicator_t*; using MPI_Datatype=ompi_datatype_t*; using MPI_Op=ompi_op_t*;
extern ompi_communicator_t ompi_mpi_comm_world;
extern ompi_datatype_t ompi_mpi_int,ompi_mpi_double,ompi_mpi_cxx_dblcplex;
extern ompi_op_t ompi_mpi_op_max;
int MPI_Init(int*,char***); int MPI_Finalize(); int MPI_Abort(MPI_Comm,int);
int MPI_Comm_rank(MPI_Comm,int*); int MPI_Comm_size(MPI_Comm,int*);
int MPI_Barrier(MPI_Comm); double MPI_Wtime();
int MPI_Bcast(void*,int,MPI_Datatype,int,MPI_Comm);
int MPI_Reduce(const void*,void*,int,MPI_Datatype,MPI_Op,int,MPI_Comm);
int MPI_Scatterv(const void*,const int*,const int*,MPI_Datatype,void*,int,MPI_Datatype,int,MPI_Comm);
int MPI_Gatherv(const void*,int,MPI_Datatype,void*,const int*,const int*,MPI_Datatype,int,MPI_Comm);
int MPI_Allgatherv(const void*,int,MPI_Datatype,void*,const int*,const int*,MPI_Datatype,MPI_Comm);
}
#define MPI_COMM_WORLD (&ompi_mpi_comm_world)
#define MPI_INT (&ompi_mpi_int)
#define MPI_DOUBLE (&ompi_mpi_double)
#define MPI_CXX_DOUBLE_COMPLEX (&ompi_mpi_cxx_dblcplex)
#define MPI_MAX (&ompi_mpi_op_max)
