#pragma once

#include <string>
#include <vector>
#include <cstdint>

#define LOG_DEBUG std::cout<<"[UGC_2D_LIB][d]"
#define LOG_INFO std::cout<<"[UGC_2D_LIB][i]"
#define LOG_ERROR std::cout<<"[UGC_2D_LIB][e]"

namespace ugc_2d{

  enum class ALG{STD, OMP, CUDA};

  struct piece {
    uint32_t y;
    uint32_t x;
    uint32_t cost;
    uint32_t max_instance;
  };

  struct cut {

  };

  class UCG_2D_Lib{
    public:
      explicit UCG_2D_Lib(const std::string& _ugc_file_path, ALG _alg);
      explicit UCG_2D_Lib(const std::vector<piece>& _cuts,
                          uint32_t _master_w, uint32_t _master_h,
                          ALG _alg);

      int32_t execute(std::vector<cut>& _res_cuts);
      int32_t execute(std::vector<cut>& _res_cut, uint32_t _master_w, uint32_t _master_h);

    private:
      void parse_gc_file(const std::string& _file_path);

      void std_UGC_2D();
      void omp_UGC_2D();
      void cuda_UGC_2D();
      void normal_cuts();


    private:
      uint32_t m_master_W = 0;
      uint32_t m_master_H = 0;
      uint32_t m_cut_W = 0;
      uint32_t m_cut_H = 0;
      std::vector<uint32_t> m_y_cuts;
      std::vector<uint32_t> m_w_cuts;
      std::vector<uint32_t> m_master;
      std::vector<piece> m_pieces;

      std::string m_ugc_data_file;

  };

}
