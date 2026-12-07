#include "blur/filter.hpp"
#include <algorithm>
#include <cmath>
namespace blur {
void low_pass(std::vector<C>& spectrum,int W,int H,int start,int rows,double cutoff) {
            for(int j=0;j<rows;j++) for(int u=0;u<W;u++) {
                double fx=double(std::min(u,W-u))/W,fy=double(std::min(start+j,H-start-j))/H;
                if(std::hypot(fx,fy)>cutoff) spectrum[size_t(j)*W+u]=0.;
            }
}
}
