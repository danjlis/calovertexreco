#include "TMath.h"
#include "TGraphErrors.h"
#include "TF1.h"
#include "TLorentzVector.h"
#include "CaloVertex.h"
#include <g4main/PHG4TruthInfoContainer.h>
#include <g4main/PHG4VtxPoint.h>
#include <g4main/PHG4Particle.h>
#include <TMath.h>
#include <calobase/RawTowerGeom.h>

#include <jetbase/Jet.h>
#include <jetbase/Jetv1.h>
#include <jetbase/Jetv2.h>
#include <jetbase/JetContainer.h>
#include <jetbase/JetContainerv1.h>

//for vetex information
#include <globalvertex/GlobalVertex.h>
#include <globalvertex/GlobalVertexMap.h>
#include <vector>

#include <fun4all/Fun4AllReturnCodes.h>
#include <phool/PHCompositeNode.h>
#include <phool/PHIODataNode.h>
#include <phool/PHNode.h>
#include <phool/PHNodeIterator.h>
#include <phool/PHObject.h>
#include <phool/getClass.h>
// G4Cells includes

#include <iostream>

#include <map>

//____________________________________________________________________________..
CaloVertex::CaloVertex(const std::string &name, const std::string &outfilename):
SubsysReco(name)
  
{

  _foutname = outfilename;  
  m_calo_nodename = "TOWERINFO_CALIB";
}

//____________________________________________________________________________..
CaloVertex::~CaloVertex()
{

}

//____________________________________________________________________________..
int CaloVertex::Init(PHCompositeNode *topNode)
{


  h_vertex_event = new TH1D("h_vertex_event",";;", 200, -200, 200);
  
  if (Verbosity()) std::cout << __FUNCTION__ << __LINE__<<std::endl;

  _f = new TFile( _foutname.c_str(), "RECREATE");

  std::cout << " making a file = " <<  _foutname.c_str() << " , _f = " << _f << std::endl;
  //triggeranalyzer = new TriggerAnalyzer();
  _tree = new TTree("ttree","a persevering date tree");
  //triggeranalyzer->UseEmulator(m_useEmulator);
  std::cout << "Initing truth jets" << std::endl;
  _tree->Branch("truth_vertex_x", &b_truth_vertex_x);
  _tree->Branch("truth_vertex_y", &b_truth_vertex_y);
  _tree->Branch("truth_vertex_z", &b_truth_vertex_z);

  _i_event = 0;

  // _tree->Branch("emcal_good",&b_emcal_good);
  // _tree->Branch("emcal_energy",&b_emcal_energy);
  // _tree->Branch("emcal_time",&b_emcal_time);
  // _tree->Branch("emcal_phibin",&b_emcal_phibin);
  // _tree->Branch("emcal_etabin",&b_emcal_etabin);
  // _tree->Branch("emcal_phi",&b_emcal_phi);
  // _tree->Branch("emcal_eta",&b_emcal_eta);
  
  // _tree->Branch("hcalin_good",&b_hcalin_good);
  // _tree->Branch("hcalin_energy",&b_hcalin_energy);
  // _tree->Branch("hcalin_time",&b_hcalin_time);
  // _tree->Branch("hcalin_phibin",&b_hcalin_phibin);
  // _tree->Branch("hcalin_etabin",&b_hcalin_etabin);
  // _tree->Branch("hcalin_phi",&b_hcalin_phi);
  // _tree->Branch("hcalin_eta",&b_hcalin_eta);
  
  // _tree->Branch("hcalout_good",&b_hcalout_good);
  // _tree->Branch("hcalout_energy",&b_hcalout_energy);
  // _tree->Branch("hcalout_time",&b_hcalout_time);
  // _tree->Branch("hcalout_phibin",&b_hcalout_phibin);
  // _tree->Branch("hcalout_etabin",&b_hcalout_etabin);
  // _tree->Branch("hcalout_phi",&b_hcalout_phi);
  // _tree->Branch("hcalout_eta",&b_hcalout_eta);

  _tree->Branch("mbd_vertex_z", &b_mbd_vertex_z, "mbd_vertex_z/F");
  _tree->Branch("calo_vertex_z", &b_calo_vertex_z, "calo_vertex_z/F");
  _tree->Branch("emcal_vertex_z", &b_emcal_vertex_z, "emcal_vertex_z/F");
  _tree->Branch("hcalin_vertex_z", &b_hcalin_vertex_z, "hcalin_vertex_z/F");
  _tree->Branch("hcalout_vertex_z", &b_hcalout_vertex_z, "hcalout_vertex_z/F");

  _tree->Branch("emcal_z", &b_emcal_z, "emcal_z/F");
  _tree->Branch("hcalin_z", &b_hcalin_z, "hcalin_z/F");
  _tree->Branch("hcalout_z", &b_hcalout_z, "hcalout_z/F");

  _tree->Branch("emcal_E", &b_emcal_E, "emcal_E/F");
  _tree->Branch("hcalin_E", &b_hcalin_E, "hcalin_E/F");
  _tree->Branch("hcalout_E", &b_hcalout_E, "hcalout_E/F");

  b_jet_pt = new std::vector<float>();
  b_jet_phi = new std::vector<float>();
  b_jet_eta = new std::vector<float>();
  _tree->Branch("jet_pt", &b_jet_pt);
  _tree->Branch("jet_phi", &b_jet_phi);
  _tree->Branch("jet_eta", &b_jet_eta);

  b_reco_jet_skew_vertex = new std::vector<float>();
  b_reco_jet_pt = new std::vector<float>();
  b_reco_jet_phi = new std::vector<float>();
  b_reco_jet_eta = new std::vector<float>();
  _tree->Branch("reco_jet_pt", &b_reco_jet_pt);
  _tree->Branch("reco_jet_skew_vertex", &b_reco_jet_skew_vertex);
  _tree->Branch("reco_jet_phi", &b_reco_jet_phi);
  _tree->Branch("reco_jet_eta", &b_reco_jet_eta);

  b_reco_jet_emcal_e = new std::vector<float>();
  b_reco_jet_emcal_eta = new std::vector<float>();
  b_reco_jet_emcal_z = new std::vector<float>();
  b_reco_jet_emcal_phi = new std::vector<float>();
  b_reco_jet_emcal_rho = new std::vector<float>();

  _tree->Branch("reco_jet_emcal_e", &b_reco_jet_emcal_e);
  _tree->Branch("reco_jet_emcal_eta", &b_reco_jet_emcal_eta);
  _tree->Branch("reco_jet_emcal_z", &b_reco_jet_emcal_z);
  _tree->Branch("reco_jet_emcal_phi", &b_reco_jet_emcal_phi);
  _tree->Branch("reco_jet_emcal_rho", &b_reco_jet_emcal_rho);

  b_reco_jet_hcalout_e = new std::vector<float>();
  b_reco_jet_hcalout_eta = new std::vector<float>();
  b_reco_jet_hcalout_z = new std::vector<float>();
  b_reco_jet_hcalout_phi = new std::vector<float>();
  b_reco_jet_hcalout_rho = new std::vector<float>();

  _tree->Branch("reco_jet_hcalout_e", &b_reco_jet_hcalout_e);
  _tree->Branch("reco_jet_hcalout_eta", &b_reco_jet_hcalout_eta);
  _tree->Branch("reco_jet_hcalout_z", &b_reco_jet_hcalout_z);
  _tree->Branch("reco_jet_hcalout_phi", &b_reco_jet_hcalout_phi);
  _tree->Branch("reco_jet_hcalout_rho", &b_reco_jet_hcalout_rho);

  b_reco_jet_hcalin_e = new std::vector<float>();
  b_reco_jet_hcalin_eta = new std::vector<float>();
  b_reco_jet_hcalin_z = new std::vector<float>();
  b_reco_jet_hcalin_phi = new std::vector<float>();
  b_reco_jet_hcalin_rho = new std::vector<float>();

  _tree->Branch("reco_jet_hcalin_e", &b_reco_jet_hcalin_e);
  _tree->Branch("reco_jet_hcalin_eta", &b_reco_jet_hcalin_eta);
  _tree->Branch("reco_jet_hcalin_z", &b_reco_jet_hcalin_z);
  _tree->Branch("reco_jet_hcalin_phi", &b_reco_jet_hcalin_phi);
  _tree->Branch("reco_jet_hcalin_rho", &b_reco_jet_hcalin_rho);


  //  _tree->Branch("average_t", &b_average_t, "average_t[3][24]");

  std::cout << "Done initing the treemaker"<<std::endl;  
  return Fun4AllReturnCodes::EVENT_OK;
}

//____________________________________________________________________________..
int CaloVertex::InitRun(PHCompositeNode *topNode)
{
  if (Verbosity()) std::cout << __FUNCTION__ << __LINE__<<std::endl;
  return Fun4AllReturnCodes::EVENT_OK;
}

//____________________________________________________________________________..

int CaloVertex::process_event(PHCompositeNode *topNode)
{

  if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
  b_truth_vertex_x = 0;
  b_truth_vertex_y = 0;
  b_truth_vertex_z = 0;

  // for (int i = 0; i < 8; i++)
  //   {
  //     emcal_tower_stripe_z[i].fill(0);
  //     hcalin_tower_stripe_z[i].fill(0);
  //     hcalout_tower_stripe_z[i].fill(0);

  //     emcal_tower_stripe_E[i].fill(0);
  //     hcalin_tower_stripe_E[i].fill(0);
  //     hcalout_tower_stripe_E[i].fill(0);
  //   }

  _i_event++;

  tower_geomIH = findNode::getClass<RawTowerGeomContainer>(topNode, "TOWERGEOM_HCALIN");
  tower_geomEM = findNode::getClass<RawTowerGeomContainer>(topNode, "TOWERGEOM_CEMC");
  tower_geomOH = findNode::getClass<RawTowerGeomContainer>(topNode, "TOWERGEOM_HCALOUT");

  GlobalVertexMap* vertexmap = findNode::getClass<GlobalVertexMap>(topNode, "GlobalVertexMap");

  if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
  float vtx_z = 0;
  b_mbd_vertex_z = -999;
  if (vertexmap && !vertexmap->empty())
    {
      GlobalVertex* vtx = vertexmap->begin()->second;
      if (vtx)
  	{
  	  vtx_z = vtx->get_z();
  	  b_mbd_vertex_z = vtx_z;
  	}
    }
  hcalin_towers = findNode::getClass<TowerInfoContainer>(topNode, m_calo_nodename + "_HCALIN");
  hcalout_towers = findNode::getClass<TowerInfoContainer>(topNode, m_calo_nodename + "_HCALOUT");
  emcal_towers = findNode::getClass<TowerInfoContainer>(topNode, m_calo_nodename + "_CEMC");
  emcalre_towers = findNode::getClass<TowerInfoContainer>(topNode, m_calo_nodename + "_CEMC_RETOWER");
  PHG4TruthInfoContainer *truthinfo = findNode::getClass<PHG4TruthInfoContainer>(topNode, "G4TruthInfo");
  if (truthinfo)
    {   
      PHG4VtxPoint *gvertex = truthinfo->GetPrimaryVtx(truthinfo->GetPrimaryVertexIndex());
      b_truth_vertex_z = gvertex->get_z();
      b_truth_vertex_x = gvertex->get_x();
      b_truth_vertex_y = gvertex->get_y();
      
    }

  b_jet_pt->clear();
  b_jet_phi->clear();
  b_jet_eta->clear();

  JetContainer *jetstruth = findNode::getClass<JetContainer>(topNode, "AntiKt_Truth_r04");

  if (jetstruth)
    {
      // zero out counters
	  
      for (auto jet : *jetstruth)
	{
	  if (jet->get_pt() < 5) continue;

	  //  std::cout << jet->get_pt() << " / " << jet->get_eta() << " / " << jet->get_phi() << std::endl;
	  b_jet_pt->push_back(jet->get_pt());
	  b_jet_phi->push_back(jet->get_phi());
	  b_jet_eta->push_back(jet->get_eta());
	}
    }


  // reco jet method
  // Go through all reco jets
  // calculate the skew of all jets

  b_reco_jet_pt->clear();//(jet->get_pt());
  b_reco_jet_skew_vertex->clear();//(jet->get_skew_vertex());
  b_reco_jet_eta->clear();//(jet->get_eta());
  b_reco_jet_phi->clear();//(jet->get_phi());

  b_reco_jet_emcal_e->clear();//(energy_emcal);
  b_reco_jet_emcal_rho->clear();//(rho_emcal);
  b_reco_jet_emcal_eta->clear();//(emcal_jet->Eta());
  b_reco_jet_emcal_z->clear();//(emcal_jet->Eta());
  b_reco_jet_emcal_phi->clear();//(emcal_jet->Phi());
  b_reco_jet_hcalin_e->clear();//(energy_hcalin);
  b_reco_jet_hcalin_rho->clear();//(rho_hcalin);
  b_reco_jet_hcalin_eta->clear();//(hcalin_jet->Eta());
  b_reco_jet_hcalin_z->clear();//(hcalin_jet->Eta());
  b_reco_jet_hcalin_phi->clear();//(hcalin_jet->Phi());
  b_reco_jet_hcalout_e->clear();//(energy_hcalout);
  b_reco_jet_hcalout_rho->clear();//(rho_hcalout);
  b_reco_jet_hcalout_eta->clear();//(hcalout_jet->Eta());
  b_reco_jet_hcalout_z->clear();//(hcalout_jet->Eta());
  b_reco_jet_hcalout_phi->clear();//(hcalout_jet->Phi());



  
  int size;
 
  float average_z[3] = {0};
  float total_E[3] = {0};
  if (emcal_towers)
    {
      size = emcal_towers->size(); //online towers should be the same!
      for (int channel = 0; channel < size;channel++)
	{
	  _tower = emcal_towers->get_tower_at_channel(channel);
	  short good = (_tower->get_isGood() ? 1:0);
	  if (!good) continue;
	  
	  float energy = _tower->get_energy();
	  if (energy < m_energy_cut) continue;

	  //float time = _tower->get_time_float();

	  unsigned int towerkey = emcal_towers->encode_key(channel);
	  int ieta = emcal_towers->getTowerEtaBin(towerkey);
	  int iphi = emcal_towers->getTowerPhiBin(towerkey);

	  const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid(RawTowerDefs::CalorimeterId::CEMC, ieta, iphi);
	  if (emcal_r < 10)
	    {
	       emcal_r = tower_geomEM->get_tower_geometry(key)->get_center_radius();
	    }
	  float tower_z = tower_geomEM->get_tower_geometry(key)->get_center_z();
	  average_z[0] += tower_z*energy;
	  total_E[0] += energy;

	}
    }

  if (hcalin_towers )
    {

      size = hcalin_towers->size(); //online towers should be the same!
      for (int channel = 0; channel < size;channel++)
	{
	  _tower = hcalin_towers->get_tower_at_channel(channel);
	  float energy = _tower->get_energy();
	  if (energy < m_energy_cut) continue;
	  //float time = _tower->get_time_float();	  
	  short good = (_tower->get_isGood() ? 1:0);
	  if (!good) continue;
	  
	  unsigned int towerkey = hcalin_towers->encode_key(channel);
	  int ieta = hcalin_towers->getTowerEtaBin(towerkey);
	  int iphi = hcalin_towers->getTowerPhiBin(towerkey);
	  const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid(RawTowerDefs::CalorimeterId::HCALIN, ieta, iphi);
	  float tower_z = tower_geomIH->get_tower_geometry(key)->get_center_z();
	  if (hcalin_r < 10)
	    {
	       hcalin_r = tower_geomIH->get_tower_geometry(key)->get_center_radius();
	    }

	  average_z[1] += tower_z*energy;
	  total_E[1] += energy;
	}
    }
  if (hcalout_towers )
    {

      size = hcalout_towers->size(); //online towers should be the same!
      for (int channel = 0; channel < size;channel++)
	{
	  _tower = hcalout_towers->get_tower_at_channel(channel);
	  float energy = _tower->get_energy();
	  if (energy < m_energy_cut) continue;
	  //float time = _tower->get_time_float();	  
	  unsigned int towerkey = hcalout_towers->encode_key(channel);
	  int ieta = hcalout_towers->getTowerEtaBin(towerkey);
	  int iphi = hcalout_towers->getTowerPhiBin(towerkey);
	  short good = (_tower->get_isGood() ? 1:0);

	  if (!good) continue;

	  const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid(RawTowerDefs::CalorimeterId::HCALOUT, ieta, iphi);

	  if (hcalout_r < 10)
	    {
	      hcalout_r = tower_geomOH->get_tower_geometry(key)->get_center_radius();
	    }
	  float tower_z = tower_geomOH->get_tower_geometry(key)->get_center_z();
	  average_z[2] += tower_z*energy;
	  total_E[2] += energy;
	}
    }


  
  b_emcal_vertex_z = average_z[0]/total_E[0];
  b_hcalin_vertex_z = average_z[1]/total_E[1];
  b_hcalout_vertex_z = average_z[2]/total_E[2];
  b_calo_vertex_z = (average_z[0] + average_z[1] + average_z[2])/(total_E[0] + total_E[1] + total_E[2]);

  b_emcal_z = average_z[0];
  b_hcalin_z = average_z[1];
  b_hcalout_z = average_z[2];

  b_emcal_E = total_E[0];
  b_hcalin_E = total_E[1];
  b_hcalout_E = total_E[2];

  std::string recoJetName = "AntiKt_TowerInfo_r06";
  TGraphErrors *g = new TGraphErrors(3);
  
  JetContainer *jets = findNode::getClass<JetContainer>(topNode, recoJetName);
  if (jets)
    {
      if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
      // zero out counters
      for (auto jet : *jets)
	{

	  
	  if (jet->get_pt() < 5) continue;

	  float energy_hcalin = 0;
	  float energy_hcalout = 0;
	  float energy_emcal = 0;

	  float rho_emcal = 0;
	  float rho_hcalin = 0;
	  float rho_hcalout = 0;

	  TLorentzVector emcal_jet;
	  TLorentzVector hcalin_jet;
	  TLorentzVector hcalout_jet;
	  emcal_jet.SetPxPyPzE(0, 0, 0, 0);
	  hcalin_jet.SetPxPyPzE(0, 0, 0, 0);
	  hcalout_jet.SetPxPyPzE(0, 0, 0, 0);
	  
	  if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
	  for (auto comp : jet->get_comp_vec())
	    {
	      unsigned int channel = comp.second;
	      TowerInfo *tower;
	      float tower_eT = 0;
	      if (comp.first == 26 || comp.first == 30)
		{  // IHcal
		  if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
		  tower = hcalin_towers->get_tower_at_channel(channel);
		  
		  if (!tower || !tower_geomIH)
		    {
		      continue;
		    }

		  unsigned int calokey = hcalin_towers->encode_key(channel);

		  int ieta = hcalin_towers->getTowerEtaBin(calokey);
		  int iphi = hcalin_towers->getTowerPhiBin(calokey);

		  const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid(RawTowerDefs::CalorimeterId::HCALIN, ieta, iphi);
		  float tower_phi = tower_geomIH->get_tower_geometry(key)->get_phi();
		  float tower_eta = tower_geomIH->get_tower_geometry(key)->get_eta();
		  tower_eT = tower->get_energy()/cosh(tower_eta);;

		  TLorentzVector v;
		  v.SetPtEtaPhiM(tower_eT, tower_eta, tower_phi, 0);
		  hcalin_jet += v;
		}
	      else if (comp.first == 27 || comp.first == 31)
		{  // OHCAL
		  if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
		  tower = hcalout_towers->get_tower_at_channel(channel);
		  if (!tower || !tower_geomOH)
		    {
		      continue;
		    }
		  unsigned int calokey = hcalout_towers->encode_key(channel);

		  int ieta = hcalout_towers->getTowerEtaBin(calokey);
		  int iphi = hcalout_towers->getTowerPhiBin(calokey);

		  const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid(RawTowerDefs::CalorimeterId::HCALOUT, ieta, iphi);
		  float tower_phi = tower_geomOH->get_tower_geometry(key)->get_phi();
		  float tower_eta = tower_geomOH->get_tower_geometry(key)->get_eta();
		  // tower energy and tower_eT

		  tower_eT = tower->get_energy() / std::cosh(tower_eta);
		  TLorentzVector v;
		  v.SetPtEtaPhiM(tower_eT, tower_eta, tower_phi, 0);
		  hcalout_jet += v;

		}	       
	      else if (comp.first == 28 || comp.first == 29)
		{  // EMCAL
		  if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
		  tower = emcalre_towers->get_tower_at_channel(channel);

		  if (!tower || !tower_geomOH)
		    {
		      continue;
		    }
		  unsigned int calokey = emcalre_towers->encode_key(channel);

		  int ieta = emcalre_towers->getTowerEtaBin(calokey);
		  int iphi = emcalre_towers->getTowerPhiBin(calokey);

		  const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid(RawTowerDefs::CalorimeterId::HCALIN, ieta, iphi);
		  float tower_phi = tower_geomIH->get_tower_geometry(key)->get_phi();
		  float tower_eta = tower_geomIH->get_tower_geometry(key)->get_eta();
		  // tower energy and tower_eT
		  tower_eT = tower->get_energy() / std::cosh(tower_eta);
		  TLorentzVector v;
		  v.SetPtEtaPhiM(tower_eT, tower_eta, tower_phi, 0);
		  emcal_jet += v;
		}	       

	    }

	  TF1 *fline = new TF1("fline", "[0] + [1]*x", 0, 200);
	  
	  for (auto comp : jet->get_comp_vec())
	    {
	      unsigned int channel = comp.second;
	      TowerInfo *tower;
	      float tower_e = 0;

	      if (comp.first == 26 || comp.first == 30)
		{  // IHcal
		  if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
		  tower = hcalin_towers->get_tower_at_channel(channel);
		  
		  if (!tower || !tower_geomIH)
		    {
		      continue;
		    }

		  unsigned int calokey = hcalin_towers->encode_key(channel);

		  int ieta = hcalin_towers->getTowerEtaBin(calokey);
		  int iphi = hcalin_towers->getTowerPhiBin(calokey);

		  const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid(RawTowerDefs::CalorimeterId::HCALIN, ieta, iphi);
		  float tower_phi = tower_geomIH->get_tower_geometry(key)->get_phi();
		  float tower_eta = tower_geomIH->get_tower_geometry(key)->get_eta();

		  tower_e = tower->get_energy();
		  float deta = fabs(hcalin_jet.Eta() - tower_eta);
		  float dphi = fabs(hcalin_jet.Phi() - tower_phi);

		  if (dphi > TMath::Pi()) dphi = 2*TMath::Pi() - dphi;

		  rho_hcalin += sqrt(dphi*dphi + deta*deta) * ( tower_e );
		  energy_hcalin += tower_e;
		}
	      else if (comp.first == 27 || comp.first == 31)
		{  // OHCAL
		  if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
		  tower = hcalout_towers->get_tower_at_channel(channel);
		  if (!tower || !tower_geomOH)
		    {
		      continue;
		    }
		  unsigned int calokey = hcalout_towers->encode_key(channel);

		  int ieta = hcalout_towers->getTowerEtaBin(calokey);
		  int iphi = hcalout_towers->getTowerPhiBin(calokey);

		  const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid(RawTowerDefs::CalorimeterId::HCALOUT, ieta, iphi);
		  float tower_phi = tower_geomOH->get_tower_geometry(key)->get_phi();
		  float tower_eta = tower_geomOH->get_tower_geometry(key)->get_eta();
		  // tower energy and tower_eT
		  tower_e = tower->get_energy();
		  float deta = fabs(hcalout_jet.Eta() - tower_eta);
		  float dphi = fabs(hcalout_jet.Phi() - tower_phi);

		  if (dphi > TMath::Pi()) dphi = 2*TMath::Pi() - dphi;

		  rho_hcalout += sqrt(dphi*dphi + deta*deta) * ( tower_e );
		  energy_hcalout += tower_e;

		}	       
	      else if (comp.first == 28 || comp.first == 29)
		{  // EMCAL
		  if (Verbosity()) std::cout << __FILE__ << " "<< __LINE__<<" "<<std::endl;
		  tower = emcalre_towers->get_tower_at_channel(channel);

		  if (!tower || !tower_geomOH)
		    {
		      continue;
		    }
		  unsigned int calokey = emcalre_towers->encode_key(channel);

		  int ieta = emcalre_towers->getTowerEtaBin(calokey);
		  int iphi = emcalre_towers->getTowerPhiBin(calokey);

		  const RawTowerDefs::keytype key = RawTowerDefs::encode_towerid(RawTowerDefs::CalorimeterId::HCALIN, ieta, iphi);
		  float tower_phi = tower_geomIH->get_tower_geometry(key)->get_phi();
		  float tower_eta = tower_geomIH->get_tower_geometry(key)->get_eta();
		  // tower energy and tower_eT
		  tower_e = tower->get_energy();
		  float deta = fabs(emcal_jet.Eta() - tower_eta);
		  float dphi = fabs(emcal_jet.Phi() - tower_phi);

		  if (dphi > TMath::Pi()) dphi = 2*TMath::Pi() - dphi;

		  rho_emcal += sqrt(dphi*dphi + deta*deta) * ( tower_e );
		  energy_emcal += tower_e;
		}	       

	    }

	  rho_emcal /= energy_emcal;
	  rho_hcalin /= energy_hcalin;
	  rho_hcalout /= energy_hcalout;

	  b_reco_jet_pt->push_back(jet->get_pt());
	  b_reco_jet_eta->push_back(jet->get_eta());
	  b_reco_jet_phi->push_back(jet->get_phi());

	  float emcal_jet_z = emcal_r*sinh(emcal_jet.Eta());
	  float hcalin_jet_z = hcalin_r*sinh(hcalin_jet.Eta());
	  float hcalout_jet_z = hcalout_r*sinh(hcalout_jet.Eta());

	  float emcal_z_err = fabs(emcal_r*sinh(emcal_jet.Eta() + 0.1) - emcal_jet_z);
	  float hcalin_z_err = fabs(hcalin_r*sinh(hcalin_jet.Eta() + 0.1) - hcalin_jet_z);
	  float hcalout_z_err = fabs(hcalout_r*sinh(hcalout_jet.Eta() + 0.1) - hcalout_jet_z);

	  b_reco_jet_emcal_e->push_back(energy_emcal);
	  b_reco_jet_emcal_rho->push_back(rho_emcal);
	  b_reco_jet_emcal_eta->push_back(emcal_jet.Eta());
	  b_reco_jet_emcal_z->push_back(emcal_jet_z);	  
	  b_reco_jet_emcal_phi->push_back(emcal_jet.Phi());
	  b_reco_jet_hcalin_e->push_back(energy_hcalin);
	  b_reco_jet_hcalin_rho->push_back(rho_hcalin);
	  b_reco_jet_hcalin_eta->push_back(hcalin_jet.Eta());
	  b_reco_jet_hcalin_z->push_back(hcalin_jet_z);
	  b_reco_jet_hcalin_phi->push_back(hcalin_jet.Phi());
	  b_reco_jet_hcalout_e->push_back(energy_hcalout);
	  b_reco_jet_hcalout_rho->push_back(rho_hcalout);
	  b_reco_jet_hcalout_eta->push_back(hcalout_jet.Eta());
	  b_reco_jet_hcalout_z->push_back(hcalout_jet_z);
	  b_reco_jet_hcalout_phi->push_back(hcalout_jet.Phi());

	  g->SetPoint(0, emcal_r, emcal_jet_z);
	  g->SetPoint(1, hcalin_r, hcalin_jet_z);
	  g->SetPoint(2, hcalout_r, hcalout_jet_z);	  

	  g->SetPointError(0, 0, emcal_z_err);
	  g->SetPointError(1, 0, hcalin_z_err);
	  g->SetPointError(2, 0, hcalout_z_err);

	  g->Fit("fline");

	  b_reco_jet_skew_vertex->push_back(fline->GetParameter(0));
	  
	}
    }

  
  // b_calo_intt_vertex_z = h_vertex_event->GetMean();
  std::cout << "---------" << std::endl;
  std::cout << b_truth_vertex_z << " / " << b_calo_vertex_z << std::endl;
  std::cout << "---------" << std::endl;
  // each layer
  _tree->Fill();
   
  return Fun4AllReturnCodes::EVENT_OK;
}


//____________________________________________________________________________..
int CaloVertex::End(PHCompositeNode *topNode)
{

  _f->Write();
  _f->Close();

  return Fun4AllReturnCodes::EVENT_OK;
}

//____________________________________________________________________________..
int CaloVertex::Reset(PHCompositeNode *topNode)
{
  if (Verbosity() > 0)
    {
      std::cout << "CaloVertex::Reset(PHCompositeNode *topNode) being Reset" << std::endl;
    }
  return Fun4AllReturnCodes::EVENT_OK;
}

