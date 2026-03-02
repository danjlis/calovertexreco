#ifndef CALOVERTEX_H
#define CALOVERTEX_H



#include <fun4all/SubsysReco.h>
#include <string>
#include <vector>
#include <calobase/TowerInfoContainer.h>
#include <calobase/TowerInfoContainerv1.h>
#include <calobase/TowerInfoContainerv2.h>
#include <calobase/TowerInfoContainerv3.h>
#include <calobase/TowerInfo.h>
#include <calobase/TowerInfov4.h>
#include <calobase/RawTowerGeom.h>// jet includes
#include <calobase/RawTowerGeomContainer.h>
#include <calobase/RawTower.h>
#include <calobase/RawTowerContainer.h>

#include <jetbase/Jet.h>
#include <jetbase/JetContainer.h>
#include <jetbase/JetContainerv1.h>
#include <jetbase/Jetv2.h>

#include "TTree.h"
#include "TFile.h"
#include "TH1.h"
#include "TVector3.h"

class TVector3;
class PHCompositeNode;
class TowerInfoContainer;
class JetContainer;
class PHG4TruthInfoContainer;
class TowerBackground;

class CaloVertex : public SubsysReco
{
 public:

  CaloVertex(const std::string &name = "CaloVertex", const std::string &outfilename = "tree_calovertex.root");

  virtual ~CaloVertex();

  int Init(PHCompositeNode *topNode) override;

  int InitRun(PHCompositeNode *topNode) override;

  int process_event(PHCompositeNode *topNode) override;

  int End(PHCompositeNode *topNode) override;

  int Reset(PHCompositeNode * /*topNode*/) override;

 private:

  TFile *_f;
  TTree *_tree;
  TTree *_tree_end;

  std::string _foutname;
  std::string _nodename;
  std::string m_calo_nodename;
  int _i_event;
  
  float m_energy_cut = 0.3;  
  TowerInfo *_tower;
  TowerInfoContainer* _towers;

  RawTowerGeomContainer *tower_geomIH = nullptr;
  RawTowerGeomContainer *tower_geomEM = nullptr;
  RawTowerGeomContainer *tower_geomOH = nullptr;

  TowerInfoContainer *hcalin_towers = nullptr;
  TowerInfoContainer *hcalout_towers = nullptr;
  TowerInfoContainer *emcal_towers = nullptr;
  TowerInfoContainer *emcalre_towers = nullptr;


  std::array<std::array<float, 24>, 8> emcal_tower_stripe_z;
  std::array<std::array<float, 24>, 8> hcalout_tower_stripe_z;
  std::array<std::array<float, 24>, 8> hcalin_tower_stripe_z;
  std::array<std::array<float, 24>, 8> emcal_tower_stripe_E;
  std::array<std::array<float, 24>, 8> hcalout_tower_stripe_E;
  std::array<std::array<float, 24>, 8> hcalin_tower_stripe_E;

  float emcal_r = 0;
  float hcalin_r = 0;
  float hcalout_r = 0;

  TH1D *h_vertex_event{nullptr};
  std::vector<float> *b_jet_pt;
  std::vector<float> *b_jet_phi;
  std::vector<float> *b_jet_eta;

  std::vector<float> *b_reco_jet_skew_vertex;
  std::vector<float> *b_reco_jet_pt;
  std::vector<float> *b_reco_jet_eta;
  std::vector<float> *b_reco_jet_phi;

  std::vector<float> *b_reco_jet_emcal_e;
  std::vector<float> *b_reco_jet_emcal_rho;
  std::vector<float> *b_reco_jet_emcal_eta;
  std::vector<float> *b_reco_jet_emcal_z;
  std::vector<float> *b_reco_jet_emcal_phi;
  std::vector<float> *b_reco_jet_hcalin_e;
  std::vector<float> *b_reco_jet_hcalin_rho;
  std::vector<float> *b_reco_jet_hcalin_eta;
  std::vector<float> *b_reco_jet_hcalin_z;
  std::vector<float> *b_reco_jet_hcalin_phi;
  std::vector<float> *b_reco_jet_hcalout_e;
  std::vector<float> *b_reco_jet_hcalout_rho;
  std::vector<float> *b_reco_jet_hcalout_eta;
  std::vector<float> *b_reco_jet_hcalout_z;
  std::vector<float> *b_reco_jet_hcalout_phi;

  float b_mbd_vertex_z;
  float b_calo_vertex_z;
  float b_calo_intt_vertex_z;
  float b_emcal_vertex_z;
  float b_hcalin_vertex_z;
  float b_hcalout_vertex_z;

  float b_emcal_z;
  float b_hcalin_z;
  float b_hcalout_z;

  float b_emcal_E;
  float b_hcalin_E;
  float b_hcalout_E;

  float b_truth_vertex_x;  
  float b_truth_vertex_y;
  float b_truth_vertex_z;

  //float b_average_t[3][24];
};

#endif
