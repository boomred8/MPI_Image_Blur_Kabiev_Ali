#include "blur/decomposition.hpp"
namespace blur {
StripLayout split_rows(int W,int H,int P,int rank) {
    StripLayout layout;
    layout.counts.resize(P); layout.offsets.resize(P);
    for(int p=0,off=0;p<P;p++) {
        layout.counts[p]=(H/P+(p<H%P))*W;
        layout.offsets[p]=off; off+=layout.counts[p];
    }
    layout.rows=layout.counts[rank]/W;
    layout.start=layout.offsets[rank]/W;
    return layout;
}
}
