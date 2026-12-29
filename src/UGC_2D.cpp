#include "UGC_2D.h"

#include <fstream>
#include <iostream>
#include <math.h>
#include <sstream>

namespace ugc_2d{

UCG_2D_Lib::UCG_2D_Lib(const std::string& _ugc_file_path, ALG _alg):
  m_ugc_data_file(_ugc_file_path) {

  LOG_INFO << "Reading .gc file: "<<m_ugc_data_file<<std::endl;

  parse_gc_file(m_ugc_data_file);

  ALG alg = _alg;
  switch (alg) {
  case ALG::STD: LOG_INFO<<"USING STANDARD UGC ALGORITHM"<<std::endl; break;
  case ALG::CUDA: LOG_INFO<<"USING CUDA UGC ALGORITHM"<<std::endl; break;
  case ALG::OMP: LOG_INFO<<"USING MULTITHREAD UGC ALGORITHM"<<std::endl; break;
  default: LOG_ERROR<<"ALGORITHM NOT AVAILABLE"<<std::endl;
  }

}

UCG_2D_Lib::UCG_2D_Lib(const std::vector<piece>& _cuts,
                       uint32_t _master_w, uint32_t _master_h,
                       ALG _alg) {

}

int32_t UCG_2D_Lib::execute(std::vector<cut>& _res_cuts) {

}

int32_t UCG_2D_Lib::execute(std::vector<cut>& _res_cut,
                            uint32_t _master_w, uint32_t _master_h) {

}

std::vector<std::string> tokenizer( const std::string& p_pcstStr, char delim )
{
  std::vector<std::string> tokens;
  std::stringstream   mySstream( p_pcstStr );
  std::string    temp;

  while( getline( mySstream, temp, delim ) )
    tokens.push_back( temp );

  return tokens;
}

void UCG_2D_Lib::parse_gc_file(const std::string& _file_path) {

  std::ifstream w;
  try
  {
    w.open(_file_path);
  }
  catch(char* str)
  {
    auto error = "Error in opening file: " + _file_path;
    LOG_ERROR << error <<std::endl;
    throw(error);
  }

  LOG_INFO << "Input File "<<_file_path<<" Opened"<<std::endl;

  // Get first line -> Number of pieces, master's W and master's H
  std::string line;
  getline(w,line);

  std::vector<std::string> tokens = tokenizer(line, ' ');

  auto pieces = atoi(tokens[0].c_str());
  m_master_W = atoi(tokens[1].c_str())+1;
  m_master_H = atoi(tokens[2].c_str())+1;

  LOG_INFO<<"Master's Dimensions: W = "<<m_master_W - 1<<" H = "<<m_master_H - 1 << std::endl;
  LOG_INFO<<"Available Pieces: "<<pieces<<std::endl;

  m_pieces.resize(pieces);

  // Read pieces
  int m = 0;
  while(!w.eof()){

    getline(w, line);
    tokens = tokenizer(line, ' ');

    m_pieces[m].cost = atoi(tokens[0].c_str());
    m_pieces[m].x = atoi(tokens[1].c_str());
    m_pieces[m].y = atoi(tokens[2].c_str());
    m_pieces[m].max_instance= atoi(tokens[3].c_str());

    LOG_DEBUG<<"Piece N "<<m<<" Cost: "<<m_pieces[m].cost
             <<" x: "<<m_pieces[m].x<<" y: "<< m_pieces[m].y
             <<" max occurrence: "<<m_pieces[m].max_instance<<std::endl;

    m++;
  }

  w.close();




}




}