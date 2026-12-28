#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace ugc_2d{

  enum ALG{STD, OMP, CUDA};

  struct piece {
    uint32_t h;
    uint32_t w;
    uint32_t cost;
  };

  struct cut {

  };

  class UCG_2D_Lib{
    public:
      explicit UCG_2D_Lib(const std::string& _ugc_file_path, ALG _alg);
      explicit UCG_2D_Lib(const std::vector<piece>& _cuts,
                          unsigned int _master_w, unsigned int _master_h,
                          ALG _alg);
      std::vector<cut> execute();
      std::vector<cut> execute(unsigned int _master_w, unsigned int _master_h);

    private:
      void read_ugc_file();
      void std_UGC_2D();
      void omp_UGC_2D();
      void cuda_UGC_2D();
      void normal_cuts();


    private:
      uint32_t m_master_W;
      uint32_t m_master_H;
      uint32_t m_cut_W;
      uint32_t m_cut_H;
      std::vector<uint32_t> m_y_cuts;
      std::vector<uint32_t> m_w_cuts;
      std::vector<uint32_t> m_master;
      std::vector<piece> m_pieces;

      std::string m_ugc_data_file;

  };

}
