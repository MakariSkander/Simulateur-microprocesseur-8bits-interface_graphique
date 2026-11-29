// simulation_AppDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "simulation_App.h"
#include "simulation_AppDlg.h"
#include "afxdialogex.h"
#include "Types.h"
#include "CChargeur.h"
#include <algorithm>
#include <chrono>
#include <uxtheme.h>                       // SetWindowTheme (theme classique pour les couleurs)
#pragma comment(lib, "uxtheme.lib")

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// ============================================================
//  Palette de couleurs (theme sombre "tableau de bord")
// ============================================================
static const COLORREF COULEUR_FOND       = RGB(30, 37, 48);    // fond de la fenetre
static const COLORREF COULEUR_AFFICHEUR  = RGB(12, 16, 22);    // fond des afficheurs
static const COLORREF COULEUR_TEXTE      = RGB(220, 226, 235); // texte normal
static const COLORREF COULEUR_TEXTE_DOUX = RGB(130, 142, 158); // texte secondaire
static const COLORREF COULEUR_ACCENT     = RGB(0, 190, 230);   // cyan (titre, saisie, HALT)
static const COLORREF COULEUR_LCD        = RGB(80, 255, 120);  // vert des afficheurs
static const COLORREF COULEUR_OK         = RGB(70, 200, 110);  // etat "en cours"
static const COLORREF COULEUR_ALERTE     = RGB(240, 160, 40);  // point d'arret
static const COLORREF COULEUR_ERREUR     = RGB(235, 80, 80);   // erreur CPU
static const COLORREF COULEUR_INACTIF    = RGB(60, 68, 80);    // bouton desactive

static const COLORREF BTN_CHARGER = RGB(70, 90, 115);
static const COLORREF BTN_RUN     = RGB(46, 160, 67);
static const COLORREF BTN_STEP    = RGB(40, 120, 200);
static const COLORREF BTN_PAUSE   = RGB(210, 140, 30);
static const COLORREF BTN_RAZ     = RGB(200, 60, 60);
static const COLORREF BTN_PA      = RGB(70, 90, 115);

// Octet -> texte binaire "1010 0101"
static CString EnBinaire(unsigned char Valeur)
{
    CString s;
    for (int i = 7; i >= 0; i--)
    {
        s += ((Valeur >> i) & 1) ? _T('1') : _T('0');
        if (i == 4)
            s += _T(' ');
    }
    return s;
}

// Controles affiches facon LCD (fond noir, texte vert)
static bool EstAfficheur(int Id)
{
    return Id == IDC_TXT_PC     || Id == IDC_TXT_TIMER  || Id == IDC_TXT_SORTIE ||
           Id == IDC_TXT_ENTREE || Id == IDC_TXT_REGS1  || Id == IDC_TXT_REGS2  ||
           Id == IDC_TXT_FLAGS  || Id == IDC_TXT_CYCLES || Id == IDC_TXT_INSTR;
}


// ============================================================
//  CAboutDlg (genere par l'assistant)
// ============================================================
class CAboutDlg : public CDialogEx
{
public:
    CAboutDlg();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_ABOUTBOX };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX) {}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// ============================================================
//  CsimulationAppDlg
// ============================================================
CsimulationAppDlg::CsimulationAppDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_SIMULATION_APP_DIALOG, pParent),
      m_cpu(m_bus),                       // le CPU ne connait que le bus (contrat IBus)
      m_enCours(false)
{
    m_hIcon       = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
    m_couleurEtat = COULEUR_TEXTE_DOUX;
}

void CsimulationAppDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_LIST_PA,     m_listePA);
    DDX_Control(pDX, IDC_BTN_CHARGER, m_btnCharger);
    DDX_Control(pDX, IDC_BTN_RUN,     m_btnRun);
    DDX_Control(pDX, IDC_BTN_STEP,    m_btnStep);
    DDX_Control(pDX, IDC_BTN_PAUSE,   m_btnPause);
    DDX_Control(pDX, IDC_BTN_RAZ,     m_btnRAZ);
    DDX_Control(pDX, IDC_BTN_PA,      m_btnPA);
}

BEGIN_MESSAGE_MAP(CsimulationAppDlg, CDialogEx)
    ON_WM_SYSCOMMAND()
    ON_WM_PAINT()
    ON_WM_QUERYDRAGICON()
    ON_WM_DESTROY()
    ON_WM_CTLCOLOR()
    ON_MESSAGE(WM_SIM_MAJ, &CsimulationAppDlg::OnSimMaj)
    ON_BN_CLICKED(IDC_BTN_CHARGER, &CsimulationAppDlg::OnBnClickedCharger)
    ON_BN_CLICKED(IDC_BTN_RUN,     &CsimulationAppDlg::OnBnClickedRun)
    ON_BN_CLICKED(IDC_BTN_PAUSE,   &CsimulationAppDlg::OnBnClickedPause)
    ON_BN_CLICKED(IDC_BTN_STEP,    &CsimulationAppDlg::OnBnClickedStep)
    ON_BN_CLICKED(IDC_BTN_RAZ,     &CsimulationAppDlg::OnBnClickedRAZ)
    ON_BN_CLICKED(IDC_BTN_PA,      &CsimulationAppDlg::OnBnClickedPointArret)
    // IDC_CHECK_IN0..IDC_CHECK_IN7 doivent etre CONSECUTIFS dans Resource.h
    ON_CONTROL_RANGE(BN_CLICKED, IDC_CHECK_IN0, IDC_CHECK_IN7, &CsimulationAppDlg::OnEntreeModifiee)
END_MESSAGE_MAP()


// ------------------------------------------------------------
//  Initialisation / fermeture
// ------------------------------------------------------------
BOOL CsimulationAppDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // Menu systeme "A propos" (assistant)
    ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
    ASSERT(IDM_ABOUTBOX < 0xF000);
    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != nullptr)
    {
        CString strAboutMenu;
        if (strAboutMenu.LoadString(IDS_ABOUTBOX) && !strAboutMenu.IsEmpty())
        {
            pSysMenu->AppendMenu(MF_SEPARATOR);
            pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
        }
    }
    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    // IDC_LED_0..IDC_LED_7 doivent etre CONSECUTIFS dans Resource.h
    for (int i = 0; i < 8; i++)
        m_LED[i].SubclassDlgItem(IDC_LED_0 + i, this);

    InitialiserApparence();

    SetDlgItemText(IDC_TXT_PROGRAMME, _T("Aucun programme charge (.asm)"));
    RafraichirAffichage();
    MajBoutons();
    return TRUE;
}

void CsimulationAppDlg::OnDestroy()
{
    ArreterExecution();   // ne jamais quitter sans join() (sinon std::terminate)
    CDialogEx::OnDestroy();
}


// ------------------------------------------------------------
//  Apparence
// ------------------------------------------------------------
void CsimulationAppDlg::InitialiserApparence()
{
    // 1. pinceaux de fond
    m_brFond.CreateSolidBrush(COULEUR_FOND);
    m_brAfficheur.CreateSolidBrush(COULEUR_AFFICHEUR);
    SetBackgroundColor(COULEUR_FOND);

    // 2. polices
    m_fontTitre.CreateFont(-20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                           OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                           DEFAULT_PITCH | FF_SWISS, _T("Segoe UI"));
    m_fontAfficheur.CreateFont(-15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                               OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               FIXED_PITCH | FF_MODERN, _T("Consolas"));
    m_fontEtat.CreateFont(-14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                          DEFAULT_PITCH | FF_SWISS, _T("Segoe UI"));

    GetDlgItem(IDC_TXT_TITRE)->SetFont(&m_fontTitre);
    const int afficheurs[] = { IDC_TXT_PC, IDC_TXT_TIMER, IDC_TXT_SORTIE, IDC_TXT_ENTREE,
                               IDC_TXT_REGS1, IDC_TXT_REGS2, IDC_TXT_FLAGS, IDC_TXT_CYCLES,
                               IDC_TXT_INSTR, IDC_EDIT_PA };
    for (int id : afficheurs)
        GetDlgItem(id)->SetFont(&m_fontAfficheur);
    GetDlgItem(IDC_TXT_ETAT)->SetFont(&m_fontEtat);

    // 3. LEDs : meme fond que la fenetre
    for (int i = 0; i < 8; i++)
    {
        m_LED[i].FixeCouleurFond(COULEUR_FOND);
        m_LED[i].FixeCouleurs(COULEUR_LCD, RGB(48, 58, 70));
    }

    // 4. boutons colores
    StyliserBouton(m_btnCharger, BTN_CHARGER);
    StyliserBouton(m_btnRun,     BTN_RUN);
    StyliserBouton(m_btnStep,    BTN_STEP);
    StyliserBouton(m_btnPause,   BTN_PAUSE);
    StyliserBouton(m_btnRAZ,     BTN_RAZ);
    StyliserBouton(m_btnPA,      BTN_PA);

    // 5. checkboxes et cadres : theme classique, sinon Windows ignore nos couleurs de texte
    for (CWnd* p = GetWindow(GW_CHILD); p != nullptr; p = p->GetNextWindow())
    {
        TCHAR classe[32] = {};
        ::GetClassName(p->GetSafeHwnd(), classe, 32);
        DWORD type = p->GetStyle() & BS_TYPEMASK;
        if (_tcsicmp(classe, _T("Button")) == 0 &&
            (type == BS_GROUPBOX || type == BS_AUTOCHECKBOX))
        {
            ::SetWindowTheme(p->GetSafeHwnd(), L"", L"");
        }
    }
}

void CsimulationAppDlg::StyliserBouton(CMFCButton& Bouton, COLORREF Couleur)
{
    Bouton.m_bTransparent       = FALSE;
    Bouton.m_bDontUseWinXPTheme = TRUE;      // permet de choisir la couleur du bouton
    Bouton.m_nFlatStyle         = CMFCButton::BUTTONSTYLE_FLAT;
    Bouton.SetFaceColor(Couleur, TRUE);
    Bouton.SetTextColor(RGB(255, 255, 255));
    Bouton.SetTextHotColor(RGB(255, 255, 255));
}

// Bouton desactive = gris, active = sa couleur
void CsimulationAppDlg::ActiverBouton(CMFCButton& Bouton, bool Actif, COLORREF Couleur)
{
    Bouton.EnableWindow(Actif);
    Bouton.SetFaceColor(Actif ? Couleur : COULEUR_INACTIF, TRUE);
}

HBRUSH CsimulationAppDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    int id = pWnd->GetDlgCtrlID();

    // Afficheurs : fond noir, texte vert facon LCD
    if (EstAfficheur(id))
    {
        pDC->SetTextColor(COULEUR_LCD);
        pDC->SetBkColor(COULEUR_AFFICHEUR);
        return (HBRUSH)m_brAfficheur.GetSafeHandle();
    }

    // Zone de saisie et liste des points d'arret : fond noir, texte cyan
    if (nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_LISTBOX)
    {
        pDC->SetTextColor(COULEUR_ACCENT);
        pDC->SetBkColor(COULEUR_AFFICHEUR);
        return (HBRUSH)m_brAfficheur.GetSafeHandle();
    }

    // Tout le reste : fond de la fenetre, couleur selon le controle
    if (id == IDC_TXT_ETAT)            pDC->SetTextColor(m_couleurEtat);
    else if (id == IDC_TXT_TITRE)      pDC->SetTextColor(COULEUR_ACCENT);
    else if (id == IDC_TXT_SOUSTITRE)  pDC->SetTextColor(COULEUR_TEXTE_DOUX);
    else                               pDC->SetTextColor(COULEUR_TEXTE);

    pDC->SetBkColor(COULEUR_FOND);
    return (HBRUSH)m_brFond.GetSafeHandle();
}


// ------------------------------------------------------------
//  Execution continue : thread separe (cours Multithread)
// ------------------------------------------------------------
void CsimulationAppDlg::BoucleExecution()
{
    while (m_enCours)
    {
        WPARAM evenement = 0;
        {
            std::lock_guard<std::mutex> verrou(m_mutexSim);   // section critique courte
            if (!m_cpu.Step())                                 // 1 instruction (+ timer + interruption)
            {
                evenement = 2;                                 // HALT ou erreur
                m_enCours = false;
            }
            else if (m_pointsArret.count(m_cpu.PC()))
            {
                evenement = 1;                                 // point d'arret
                m_enCours = false;
            }
        }   // verrou rendu ici

        // Le thread NE TOUCHE JAMAIS aux controles MFC : il previent l'IHM.
        // PostMessage (asynchrone) et non SendMessage : sinon interblocage avec join().
        PostMessage(WM_SIM_MAJ, evenement, 0);

        if (m_enCours)
            std::this_thread::sleep_for(std::chrono::milliseconds(m_delaiMs));
    }
}

void CsimulationAppDlg::OnBnClickedRun()
{
    if (m_enCours)
        return;
    ArreterExecution();                 // join d'un ancien thread deja termine
    m_arretPA = false;
    m_enCours = true;

    // Lambda qui capture [this] : forme recommandee pour lancer une methode de classe
    m_threadExec = std::thread([this]()
    {
        BoucleExecution();
    });

    MajBoutons();
    RafraichirAffichage();
}

void CsimulationAppDlg::ArreterExecution()
{
    m_enCours = false;
    if (m_threadExec.joinable())
        m_threadExec.join();            // on attend la fin du thread
}

void CsimulationAppDlg::OnBnClickedPause()
{
    ArreterExecution();
    MajBoutons();
    RafraichirAffichage();
}

LRESULT CsimulationAppDlg::OnSimMaj(WPARAM wParam, LPARAM /*lParam*/)
{
    if (wParam == 1 || wParam == 2)     // le thread s'est arrete tout seul
    {
        ArreterExecution();
        m_arretPA = (wParam == 1);
    }

    RafraichirAffichage();

    if (wParam == 1)
    {
        MajBoutons();
        CString msg;
        {
            std::lock_guard<std::mutex> verrou(m_mutexSim);
            msg.Format(_T("Point d'arret atteint : PC = 0x%02X"), m_cpu.PC());
        }
        AfxMessageBox(msg, MB_ICONINFORMATION);
    }
    else if (wParam == 2)
    {
        MajBoutons();
        SignalerArretCPU();
    }
    return 0;
}

// Message quand le CPU s'arrete : HALT (normal) ou erreur (pile, opcode inconnu...)
void CsimulationAppDlg::SignalerArretCPU()
{
    CString msg;
    bool erreur;
    {
        std::lock_guard<std::mutex> verrou(m_mutexSim);
        erreur = (m_cpu.Etat() == EtatCPU::ERREUR);
        if (erreur)
            msg = _T("Erreur du processeur :\n") + CString(CA2T(m_cpu.MessageErreur().c_str()));
        else
            msg.Format(_T("Programme termine (HALT) a l'adresse 0x%02X.\nCliquez sur RAZ pour recommencer."),
                       m_cpu.PC());
    }
    AfxMessageBox(msg, erreur ? MB_ICONERROR : MB_ICONINFORMATION);
}


// ------------------------------------------------------------
//  Pas a pas, RAZ, chargement
// ------------------------------------------------------------
void CsimulationAppDlg::OnBnClickedStep()
{
    bool execute;
    {
        std::lock_guard<std::mutex> verrou(m_mutexSim);
        execute = m_cpu.Step();          // le CPU fait avancer le timer lui-meme (bus.Tick)
    }
    m_arretPA = false;
    RafraichirAffichage();
    MajBoutons();
    if (!execute)
        SignalerArretCPU();
}

void CsimulationAppDlg::OnBnClickedRAZ()
{
    ArreterExecution();
    {
        std::lock_guard<std::mutex> verrou(m_mutexSim);
        m_bus.RAZ();                                        // memoire + peripheriques a zero
        m_bus.ChargerProgramme(m_codeProgramme);            // on recharge le programme
        m_bus.PortEntree().FixeDepuisIHM(LireEntrees());    // garder l'etat des checkboxes
        m_cpu.Reset();                                      // registres, PC, SP, indicateurs
    }
    m_arretPA = false;
    MajBoutons();
    RafraichirAffichage();
}

void CsimulationAppDlg::OnBnClickedCharger()
{
    CFileDialog dlg(TRUE, _T("asm"), nullptr, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
                    _T("Programme assembleur (*.asm)|*.asm|Fichiers texte (*.txt)|*.txt|Tous les fichiers (*.*)|*.*||"));
    if (dlg.DoModal() != IDOK)
        return;

    // 1. Assemblage avec l'assembleur de l'equipe
    std::string chemin = (const char*)CT2A(dlg.GetPathName());
    SResultatAssemblage resultat = CChargeur::Assembler(chemin);
    if (!resultat.Ok)
    {
        CString msg = _T("Erreurs d'assemblage :\n\n") + CString(CA2T(resultat.Erreurs.c_str()));
        AfxMessageBox(msg, MB_ICONERROR);
        return;
    }

    // 2. Le code doit tenir dans la zone programme (0x00-0x7F)
    if (resultat.Code.size() > TAILLE_CODE_MAX)
    {
        CString msg;
        msg.Format(_T("Programme trop long : %u octets (maximum %u octets, adresses 0x00 a 0x7F)."),
                   (unsigned)resultat.Code.size(), TAILLE_CODE_MAX);
        AfxMessageBox(msg, MB_ICONERROR);
        return;
    }

    ArreterExecution();
    m_codeProgramme   = resultat.Code;
    m_ligneSource     = resultat.LigneSource;
    m_programmeCharge = true;

    CString nom;
    nom.Format(_T("%s  (%u octets, %u instructions)"), (LPCTSTR)dlg.GetFileName(),
               (unsigned)m_codeProgramme.size(), (unsigned)(m_codeProgramme.size() / TAILLE_INSTR));
    SetDlgItemText(IDC_TXT_PROGRAMME, nom);

    OnBnClickedRAZ();                    // charge le code en memoire et remet le CPU a zero
}


// ------------------------------------------------------------
//  Entrees et points d'arret
// ------------------------------------------------------------
unsigned char CsimulationAppDlg::LireEntrees()
{
    unsigned char valeur = 0;
    for (int i = 0; i < 8; i++)
    {
        if (IsDlgButtonChecked(IDC_CHECK_IN0 + i) == BST_CHECKED)
            valeur = valeur | (unsigned char)(1 << i);   // met le bit i a 1
    }
    return valeur;
}

void CsimulationAppDlg::OnEntreeModifiee(UINT /*nID*/)
{
    unsigned char valeur = LireEntrees();                // lecture IHM hors verrou
    {
        std::lock_guard<std::mutex> verrou(m_mutexSim);  // le thread lit l'entree en parallele
        m_bus.PortEntree().FixeDepuisIHM(valeur);
    }
    RafraichirAffichage();                               // l'afficheur ENTREE suit tout de suite
}

void CsimulationAppDlg::OnBnClickedPointArret()
{
    CString texte;
    GetDlgItemText(IDC_EDIT_PA, texte);
    texte.Trim();

    TCHAR* fin = nullptr;
    unsigned long valeur = _tcstoul(texte, &fin, 16);    // adresse en hexa : "0C" ou "0x0C"
    if (texte.IsEmpty() || *fin != _T('\0') || valeur > ADR_CODE_FIN)
    {
        AfxMessageBox(_T("Adresse invalide : hexa entre 00 et 7E (zone programme)."), MB_ICONWARNING);
        return;
    }
    if (valeur % TAILLE_INSTR != 0)                      // une instruction = 3 octets
    {
        AfxMessageBox(_T("Une instruction fait 3 octets : l'adresse doit etre un multiple de 3\n")
                      _T("(00, 03, 06, 09, 0C, 0F, 12...)."), MB_ICONWARNING);
        return;
    }

    unsigned char adresse = (unsigned char)valeur;
    {
        std::lock_guard<std::mutex> verrou(m_mutexSim);
        if (m_pointsArret.count(adresse)) m_pointsArret.erase(adresse);   // deja place -> retire
        else                              m_pointsArret.insert(adresse);  // sinon -> place
    }
    RafraichirListePA();
}


// ------------------------------------------------------------
//  Affichage (toujours dans le thread de l'IHM)
// ------------------------------------------------------------
void CsimulationAppDlg::MajLEDs(unsigned char Sortie)
{
    for (int i = 0; i < 8; i++)
        m_LED[i].FixeEtat(((Sortie >> i) & 1) != 0);   // bit i de la sortie
}

void CsimulationAppDlg::RafraichirAffichage()
{
    // 1. on copie l'etat sous verrou (section critique courte)...
    unsigned char sortie, entree, pc, sp, periode, op, op1, op2;
    unsigned char r[8];
    bool z, c, n, ie, timerActif;
    unsigned long long cycles;
    unsigned int nbIT;
    EtatCPU etat;
    std::string messageErreur;
    {
        std::lock_guard<std::mutex> verrou(m_mutexSim);
        sortie  = m_bus.PortSortie().Lire();
        entree  = m_bus.PortEntree().Lire();
        periode = m_bus.Timer().LirePeriode();
        timerActif = m_bus.Timer().EstActif();
        nbIT    = m_bus.Timer().LireNbInterruptions();
        pc = m_cpu.PC();
        sp = m_cpu.SP();
        for (int i = 0; i < 8; i++)
            r[i] = m_cpu.Reg(i);
        z = m_cpu.Z(); c = m_cpu.C(); n = m_cpu.N(); ie = m_cpu.IE();
        cycles = m_cpu.Cycles();
        etat   = m_cpu.Etat();
        messageErreur = m_cpu.MessageErreur();
        op  = m_bus.Observer(pc);                         // instruction a l'adresse PC
        op1 = m_bus.Observer((unsigned char)(pc + 1));
        op2 = m_bus.Observer((unsigned char)(pc + 2));
    }

    // 2. ...puis on dessine sans bloquer le thread
    MajLEDs(sortie);

    CString s;
    s.Format(_T(" PC      0x%02X"), pc);
    SetDlgItemText(IDC_TXT_PC, s);

    s.Format(_T(" TIMER   N=%-3u %s  IT %u"), periode, timerActif ? _T("ON ") : _T("OFF"), nbIT);
    SetDlgItemText(IDC_TXT_TIMER, s);

    s.Format(_T(" SORTIE  0x%02X  %s"), sortie, (LPCTSTR)EnBinaire(sortie));
    SetDlgItemText(IDC_TXT_SORTIE, s);

    s.Format(_T(" ENTREE  0x%02X  %s"), entree, (LPCTSTR)EnBinaire(entree));
    SetDlgItemText(IDC_TXT_ENTREE, s);

    s.Format(_T(" R0 %02X  R1 %02X  R2 %02X  R3 %02X"), r[0], r[1], r[2], r[3]);
    SetDlgItemText(IDC_TXT_REGS1, s);
    s.Format(_T(" R4 %02X  R5 %02X  R6 %02X  R7 %02X"), r[4], r[5], r[6], r[7]);
    SetDlgItemText(IDC_TXT_REGS2, s);

    s.Format(_T(" SP %02X   Z=%d C=%d N=%d  IE=%d"), sp, z ? 1 : 0, c ? 1 : 0, n ? 1 : 0, ie ? 1 : 0);
    SetDlgItemText(IDC_TXT_FLAGS, s);

    s.Format(_T(" CYCLES  %llu"), cycles);
    SetDlgItemText(IDC_TXT_CYCLES, s);

    if (m_programmeCharge)
    {
        CString instr(CA2T(CChargeur::Desassembler(op, op1, op2).c_str()));
        auto it = m_ligneSource.find(pc);
        if (it != m_ligneSource.end())
            s.Format(_T(" 0x%02X : %-18s (ligne %d)"), pc, (LPCTSTR)instr, it->second);
        else
            s.Format(_T(" 0x%02X : %s"), pc, (LPCTSTR)instr);
    }
    else
    {
        s = _T(" Chargez un programme .asm");
    }
    SetDlgItemText(IDC_TXT_INSTR, s);

    // 3. etat colore
    if (m_enCours)
    {
        m_couleurEtat = COULEUR_OK;
        s = _T("●  EN COURS");
    }
    else if (etat == EtatCPU::ERREUR)
    {
        m_couleurEtat = COULEUR_ERREUR;
        s = _T("●  ERREUR : ") + CString(CA2T(messageErreur.c_str()));
    }
    else if (etat == EtatCPU::ARRETE)
    {
        m_couleurEtat = COULEUR_ACCENT;
        s = _T("●  PROGRAMME TERMINE (HALT)");
    }
    else if (m_arretPA)
    {
        m_couleurEtat = COULEUR_ALERTE;
        s = _T("●  POINT D'ARRET ATTEINT");
    }
    else if (!m_programmeCharge)
    {
        m_couleurEtat = COULEUR_TEXTE_DOUX;
        s = _T("●  AUCUN PROGRAMME");
    }
    else
    {
        m_couleurEtat = COULEUR_TEXTE_DOUX;
        s = _T("●  ARRETE");
    }
    SetDlgItemText(IDC_TXT_ETAT, s);
    GetDlgItem(IDC_TXT_ETAT)->Invalidate();             // redessine avec la nouvelle couleur
}

void CsimulationAppDlg::RafraichirListePA()
{
    std::set<unsigned char> copie;
    {
        std::lock_guard<std::mutex> verrou(m_mutexSim);
        copie = m_pointsArret;
    }

    m_listePA.ResetContent();
    // Lambda : capture explicite [this] pour acceder a m_listePA et m_ligneSource (cours Lambda)
    std::for_each(copie.begin(), copie.end(), [this](unsigned char adr)
    {
        CString s;
        auto it = m_ligneSource.find(adr);
        if (it != m_ligneSource.end())
            s.Format(_T("  0x%02X   (ligne %d)"), adr, it->second);
        else
            s.Format(_T("  0x%02X"), adr);
        m_listePA.AddString(s);
    });
}

void CsimulationAppDlg::MajBoutons()
{
    bool enCours = m_enCours;
    bool cpuPret;                                       // false apres HALT ou erreur
    {
        std::lock_guard<std::mutex> verrou(m_mutexSim);
        cpuPret = (m_cpu.Etat() == EtatCPU::EN_MARCHE);
    }
    bool peutExecuter = !enCours && m_programmeCharge && cpuPret;

    ActiverBouton(m_btnCharger, !enCours,          BTN_CHARGER);
    ActiverBouton(m_btnRun,     peutExecuter,      BTN_RUN);
    ActiverBouton(m_btnStep,    peutExecuter,      BTN_STEP);
    ActiverBouton(m_btnPause,   enCours,           BTN_PAUSE);
    ActiverBouton(m_btnRAZ,     m_programmeCharge, BTN_RAZ);
}


// ------------------------------------------------------------
//  Code genere par l'assistant (icone, menu systeme)
// ------------------------------------------------------------
void CsimulationAppDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == IDM_ABOUTBOX)
    {
        CAboutDlg dlgAbout;
        dlgAbout.DoModal();
    }
    else
    {
        CDialogEx::OnSysCommand(nID, lParam);
    }
}

void CsimulationAppDlg::OnPaint()
{
    if (IsIconic())
    {
        CPaintDC dc(this);
        SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);
        int cxIcon = GetSystemMetrics(SM_CXICON);
        int cyIcon = GetSystemMetrics(SM_CYICON);
        CRect rect;
        GetClientRect(&rect);
        int x = (rect.Width() - cxIcon + 1) / 2;
        int y = (rect.Height() - cyIcon + 1) / 2;
        dc.DrawIcon(x, y, m_hIcon);
    }
    else
    {
        CDialogEx::OnPaint();
    }
}

HCURSOR CsimulationAppDlg::OnQueryDragIcon()
{
    return static_cast<HCURSOR>(m_hIcon);
}
