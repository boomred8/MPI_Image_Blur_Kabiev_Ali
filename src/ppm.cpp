#include "blur/ppm.hpp"
#include <fstream>
#include <limits>
#include <stdexcept>
namespace blur {
namespace {
std::string token(std::istream& in) {
    std::string s;
    while (in >> s) {
        if (s[0] == '#') { in.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); continue; }
        return s;
    }
    throw std::runtime_error("Unexpected end of PPM");
}
int integer(std::istream& in) {
    auto s=token(in); size_t used=0; int n=std::stoi(s,&used);
    if(used!=s.size()) throw std::runtime_error("Invalid integer");
    return n;
}
}
Image read_ppm(const std::string& path) {
    std::ifstream in(path);
    if(!in) throw std::runtime_error("Cannot open input: "+path);
    if(token(in)!="P3") throw std::runtime_error("Only ASCII PPM P3 is supported");
    Image image;
    image.width=integer(in); image.height=integer(in); image.maxval=integer(in);
    if(image.width<=0 || image.height<=0 || image.maxval<1 || image.maxval>65535 ||
       3LL*image.width*image.height>std::numeric_limits<int>::max())
        throw std::runtime_error("Invalid or too large image");
    image.pixels.resize(size_t(image.width)*image.height*3);
    for(auto& x:image.pixels) {
        x=integer(in);
        if(x<0 || x>image.maxval) throw std::runtime_error("Pixel out of range");
    }
    return image;
}
void write_ppm(const std::string& path, const Image& image) {
    std::ofstream out(path);
    if(!out) throw std::runtime_error("Cannot open output: "+path);
    out<<"P3\n"<<image.width<<' '<<image.height<<"\n"<<image.maxval<<"\n";
    for(int y=0;y<image.height;y++) {
        for(int x=0;x<image.width;x++) for(int c=0;c<3;c++)
            out<<image.pixels[(size_t(y)*image.width+x)*3+c]<<' ';
        out<<'\n';
    }
    out.close(); if(!out) throw std::runtime_error("Cannot write output");
}
}
