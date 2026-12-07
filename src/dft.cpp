#include "blur/dft.hpp"
#include <mpi.h>
#include <cmath>
namespace blur {
const double PI = std::acos(-1.0);
std::vector<C> roots(int n, bool inverse) {
    std::vector<C> a(size_t(n)*n);
    for(int k=0;k<n;k++) for(int x=0;x<n;x++)
        a[size_t(k)*n+x]=std::polar(1.0,(inverse?2:-2)*PI*k*x/n);
    return a;
}
// Каждый процесс хранит свою полосу. После горизонтального ДПФ
// Allgatherv предоставляет все строки для вертикального ДПФ всей картинки.
std::vector<C> transform(const std::vector<C>& local, int W, int H,
 int start, int rows, const std::vector<int>& counts, const std::vector<int>& offsets,
 const std::vector<C>& rw, const std::vector<C>& rh, bool inverse) {
    std::vector<C> horizontal(local.size()), all(size_t(W)*H), out(local.size());
    for(int y=0;y<rows;y++) for(int u=0;u<W;u++) {
        C sum=0.; for(int x=0;x<W;x++) sum+=local[size_t(y)*W+x]*rw[size_t(u)*W+x];
        horizontal[size_t(y)*W+u]=sum;
    }
    MPI_Allgatherv(horizontal.data(),int(horizontal.size()),MPI_CXX_DOUBLE_COMPLEX,
        all.data(),counts.data(),offsets.data(),MPI_CXX_DOUBLE_COMPLEX,MPI_COMM_WORLD);
    for(int j=0;j<rows;j++) for(int u=0;u<W;u++) {
        C sum=0.; int v=start+j;
        for(int y=0;y<H;y++) sum+=all[size_t(y)*W+u]*rh[size_t(v)*H+y];
        out[size_t(j)*W+u]=inverse?sum/double(W*H):sum;
    }
    return out;
}
}
