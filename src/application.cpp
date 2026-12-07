#include "blur/application.hpp"
#include "blur/ppm.hpp"
#include "blur/decomposition.hpp"
#include "blur/dft.hpp"
#include "blur/filter.hpp"
#include <mpi.h>
#include <algorithm>
#include <cmath>
#include <complex>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include <utility>
namespace blur {
int run(int argc,char** argv) {
    MPI_Init(&argc,&argv); int rank,P; MPI_Comm_rank(MPI_COMM_WORLD,&rank); MPI_Comm_size(MPI_COMM_WORLD,&P);
    try {
        if(argc!=4) throw std::runtime_error("Usage: blur_mpi input.ppm output.ppm cutoff (cycles/pixel)");
        std::string cs=argv[3]; size_t used=0; double cutoff=std::stod(cs,&used);
        if(used!=cs.size() || !std::isfinite(cutoff) || cutoff<0 || cutoff>std::sqrt(0.5))
            throw std::runtime_error("cutoff must be in [0, sqrt(0.5)]");
        int W=0,H=0,maxval=0; std::vector<int> image;
        if(rank==0) {
            auto input=read_ppm(argv[1]);
            W=input.width; H=input.height; maxval=input.maxval;
            image=std::move(input.pixels);
        }
        MPI_Bcast(&W,1,MPI_INT,0,MPI_COMM_WORLD); MPI_Bcast(&H,1,MPI_INT,0,MPI_COMM_WORLD);
        MPI_Bcast(&maxval,1,MPI_INT,0,MPI_COMM_WORLD);
        auto layout=split_rows(W,H,P,rank);
        const auto& counts=layout.counts;
        const auto& offsets=layout.offsets;
        int rows=layout.rows,start=layout.start;
        // Подготовка таблиц одинакова для всех запусков; входит в замер.
        MPI_Barrier(MPI_COMM_WORLD); double begin=MPI_Wtime();
        auto fw=roots(W,false),fh=roots(H,false),bw=roots(W,true),bh=roots(H,true);
        std::vector<int> result(rank==0?size_t(W)*H*3:0);
        std::vector<C> channel(rank==0?size_t(W)*H:0),local(counts[rank]),gathered(rank==0?size_t(W)*H:0);
        double localImag=0;
        for(int c=0;c<3;c++) {
            if(rank==0) for(int i=0;i<W*H;i++) channel[i]=double(image[size_t(i)*3+c]);
            MPI_Scatterv(channel.data(),counts.data(),offsets.data(),MPI_CXX_DOUBLE_COMPLEX,
                local.data(),counts[rank],MPI_CXX_DOUBLE_COMPLEX,0,MPI_COMM_WORLD);
            auto spectrum=transform(local,W,H,start,rows,counts,offsets,fw,fh,false);
            low_pass(spectrum,W,H,start,rows,cutoff);
            auto restored=transform(spectrum,W,H,start,rows,counts,offsets,bw,bh,true);
            for(auto z:restored) localImag=std::max(localImag,std::abs(z.imag()));
            MPI_Gatherv(restored.data(),counts[rank],MPI_CXX_DOUBLE_COMPLEX,gathered.data(),
                counts.data(),offsets.data(),MPI_CXX_DOUBLE_COMPLEX,0,MPI_COMM_WORLD);
            if(rank==0) for(int i=0;i<W*H;i++) result[size_t(i)*3+c]=
                int(std::clamp(std::lround(gathered[i].real()),0L,long(maxval)));
        }
        MPI_Barrier(MPI_COMM_WORLD); double elapsed=MPI_Wtime()-begin,time=0,imag=0;
        MPI_Reduce(&elapsed,&time,1,MPI_DOUBLE,MPI_MAX,0,MPI_COMM_WORLD);
        MPI_Reduce(&localImag,&imag,1,MPI_DOUBLE,MPI_MAX,0,MPI_COMM_WORLD);
        if(rank==0) {
            write_ppm(argv[2],Image{W,H,maxval,std::move(result)});
            std::cout<<std::fixed<<std::setprecision(6)<<"P="<<P<<" size="<<W<<"x"<<H<<" cutoff="<<cutoff
                <<" time_s="<<time<<" max_imag="<<std::scientific<<imag<<" output="<<argv[2]<<'\n';
        }
        MPI_Finalize(); return 0;
    } catch(const std::exception& e) { std::cerr<<"rank "<<rank<<": "<<e.what()<<'\n'; MPI_Abort(MPI_COMM_WORLD,1); return 1; }
}
}
