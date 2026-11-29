// simulation_AppDlg.h : header file
//
#pragma once

#include <set>
#include <map>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include "CLedIndicator.h"
#include "Bus.h"           // partie B (Wassim) : memoire + peripheriques
#include "Processeur.h"

// Message envoye par le thread d'execution vers l'interface
//   wParam = 0 : un pas a ete execute (rafraichir)
//   wParam = 1 : point d'arret atteint
//   wParam = 2 : le CPU s'est arrete (HALT ou erreur)
#define WM_SIM_MAJ (WM_APP + 1)

class CsimulationAppDlg : public CDialogEx
{
public:
    CsimulationAppDlg(CWnd* pParent = nullptr);

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_SIMULATION_APP_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    HICON m_hIcon;

    // ---------- Simulation (partagee entre l'IHM et le thread) ----------
    CBus                    m_bus;             // memoire + peripheriques (partie B, implemente IBus)
    CProcesseur             m_cpu;             // processeur de l'equipe (partie A)
    std::set<unsigned char> m_pointsArret;
    std::mutex              m_mutexSim;        // protege m_bus, m_cpu et m_pointsArret

    // ---------- Programme charge ----------
    std::vector<uint8_t>    m_codeProgramme;   // code machine (pour le recharger a chaque RAZ)
    std::map<int, int>      m_ligneSource;     // adresse -> ligne du fichier .asm

    // ---------- Thread d'execution continue ----------
    std::thread       m_threadExec;
    std::atomic<bool> m_enCours;               // drapeau : std::atomic, pas besoin de mutex
    int               m_delaiMs = 100;         // 1 instruction toutes les 100 ms
    bool              m_programmeCharge = false;
    bool              m_arretPA = false;       // true juste apres un point d'arret

    // ---------- Controles ----------
    CLedIndicator m_LED[8];
    CListBox      m_listePA;
    CMFCButton    m_btnCharger, m_btnRun, m_btnStep, m_btnPause, m_btnRAZ, m_btnPA;

    // ---------- Apparence ----------
    CBrush   m_brFond;                         // fond de la fenetre
    CBrush   m_brAfficheur;                    // fond noir des afficheurs
    CFont    m_fontTitre;                      // titre en haut
    CFont    m_fontAfficheur;                  // afficheurs (Consolas)
    CFont    m_fontEtat;                       // texte d'etat en gras
    COLORREF m_couleurEtat;                    // couleur du texte d'etat

    // ---------- Fonctions internes ----------
    unsigned char LireEntrees();
    void          BoucleExecution();           // code du thread
    void          ArreterExecution();
    void          RafraichirAffichage();
    void          RafraichirListePA();
    void          MajBoutons();
    void          MajLEDs(unsigned char Sortie);
    void          InitialiserApparence();
    void          StyliserBouton(CMFCButton& Bouton, COLORREF Couleur);
    void          ActiverBouton(CMFCButton& Bouton, bool Actif, COLORREF Couleur);
    void          SignalerArretCPU();          // message HALT / erreur

    // ---------- Messages ----------
    afx_msg void    OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg void    OnPaint();
    afx_msg HCURSOR OnQueryDragIcon();
    afx_msg void    OnDestroy();
    afx_msg HBRUSH  OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg LRESULT OnSimMaj(WPARAM wParam, LPARAM lParam);

    afx_msg void OnBnClickedCharger();       // Charger un programme (.asm)
    afx_msg void OnBnClickedRun();           // Execution continue
    afx_msg void OnBnClickedPause();
    afx_msg void OnBnClickedStep();          // Pas a pas
    afx_msg void OnBnClickedRAZ();           // RAZ
    afx_msg void OnBnClickedPointArret();    // Placer / retirer un point d'arret
    afx_msg void OnEntreeModifiee(UINT nID); // une des 8 checkboxes

    DECLARE_MESSAGE_MAP()
};
