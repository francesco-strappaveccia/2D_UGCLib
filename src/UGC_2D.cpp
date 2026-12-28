#include "UGC_2D.h"
#include "iostream"

namespace ugc_2d{

UCG_2D_Lib::UCG_2D_Lib(const std::string& _ugc_file_path, ALG _alg) {
  std::cout<<"CTOR test"<<std::endl;
}

UCG_2D_Lib::UCG_2D_Lib(const std::vector<piece>& _cuts,
                       unsigned int _master_w, unsigned int _master_h,
                       ALG _alg) {

}

std::vector<cut> execute() {

}

std::vector<cut> execute(unsigned int _master_w, unsigned int _master_h) {

}

void read_ugc_file();


}