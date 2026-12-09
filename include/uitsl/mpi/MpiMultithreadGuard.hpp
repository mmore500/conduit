#pragma once
#ifndef UITSL_MPI_MPIMULTITHREADGUARD_HPP_INCLUDE
#define UITSL_MPI_MPIMULTITHREADGUARD_HPP_INCLUDE

#include <mpi.h>

#include "../debug/err_verify.hpp"

#include "mpi_init_utils.hpp"

namespace uitsl {

struct MpiMultithreadGuard {

  #ifndef __EMSCRIPTEN__
  MpiMultithreadGuard() { uitsl::mpi_init_multithread(); }

  ~MpiMultithreadGuard() { uitsl::err_verify( MPI_Finalize() ); }
  #endif // #ifndef __EMSCRIPTEN__

};

} // namespace uitsl

#endif // #ifndef UITSL_MPI_MPIMULTITHREADGUARD_HPP_INCLUDE
