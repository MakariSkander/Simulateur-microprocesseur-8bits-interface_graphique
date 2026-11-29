#include "pch.h"
#include "CLedIndicator.h"

BEGIN_MESSAGE_MAP(CLedIndicator, CStatic)
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

// Melange deux couleurs : PourcentA % de A + (100 - PourcentA) % de B
static COLORREF Melange(COLORREF A, COLORREF B, int PourcentA)
{
    int pB = 100 - PourcentA;
    return RGB((GetRValue(A) * PourcentA + GetRValue(B) * pB) / 100,
               (GetGValue(A) * PourcentA + GetGValue(B) * pB) / 100,
               (GetBValue(A) * PourcentA + GetBValue(B) * pB) / 100);
}

CLedIndicator::CLedIndicator()
{
    Etat           = false;
    CouleurAllumee = RGB(60, 255, 110);    // vert vif
    CouleurEteinte = RGB(48, 58, 70);      // gris fonce
    CouleurFond    = ::GetSysColor(COLOR_BTNFACE);
}

CLedIndicator::~CLedIndicator()
{
}

void CLedIndicator::FixeEtat(bool NouvelEtat)
{
    if (Etat == NouvelEtat)
        return;                             // rien a redessiner
    Etat = NouvelEtat;
    if (GetSafeHwnd())
        Invalidate();                       // provoque un nouveau OnPaint
}

bool CLedIndicator::LireEtat()
{
    return Etat;
}

void CLedIndicator::FixeCouleurs(COLORREF Allumee, COLORREF Eteinte)
{
    CouleurAllumee = Allumee;
    CouleurEteinte = Eteinte;
    if (GetSafeHwnd())
        Invalidate();
}

void CLedIndicator::FixeCouleurFond(COLORREF Fond)
{
    CouleurFond = Fond;
    if (GetSafeHwnd())
        Invalidate();
}

BOOL CLedIndicator::OnEraseBkgnd(CDC* /*pDC*/)
{
    return TRUE;                            // fond peint dans OnPaint (pas de scintillement)
}

void CLedIndicator::OnPaint()
{
    CPaintDC dc(this);

    CRect rc;
    GetClientRect(&rc);
    dc.FillSolidRect(&rc, CouleurFond);

    // cercle exterieur (halo) : le plus grand possible, centre
    int d = min(rc.Width(), rc.Height()) - 2;
    CRect cercle(0, 0, d, d);
    cercle.OffsetRect(rc.left + (rc.Width() - d) / 2, rc.top + (rc.Height() - d) / 2);

    // coeur de la LED : un peu plus petit que le halo
    CRect coeur = cercle;
    coeur.DeflateRect(d / 6, d / 6);

    COLORREF cHalo   = Etat ? Melange(CouleurAllumee, CouleurFond, 35) : CouleurFond;
    COLORREF cCoeur  = Etat ? CouleurAllumee : CouleurEteinte;
    COLORREF cBord   = Etat ? CouleurAllumee : Melange(RGB(255, 255, 255), CouleurEteinte, 15);
    COLORREF cReflet = Etat ? Melange(RGB(255, 255, 255), CouleurAllumee, 65)
                            : Melange(RGB(255, 255, 255), CouleurEteinte, 12);

    CBrush pinceauHalo(cHalo),   pinceauCoeur(cCoeur),   pinceauReflet(cReflet);
    CPen   styloHalo(PS_SOLID, 1, cHalo), styloCoeur(PS_SOLID, 1, cBord), styloReflet(PS_SOLID, 1, cReflet);

    CBrush* ancienPinceau = dc.SelectObject(&pinceauHalo);
    CPen*   ancienStylo   = dc.SelectObject(&styloHalo);

    // 1. halo (seulement visible quand la LED est allumee)
    if (Etat)
        dc.Ellipse(&cercle);

    // 2. coeur
    dc.SelectObject(&pinceauCoeur);
    dc.SelectObject(&styloCoeur);
    dc.Ellipse(&coeur);

    // 3. petit reflet en haut a gauche (effet "verre")
    CRect reflet(coeur.left + coeur.Width() / 5,
                 coeur.top + coeur.Height() / 6,
                 coeur.left + coeur.Width() / 2,
                 coeur.top + coeur.Height() / 2);
    dc.SelectObject(&pinceauReflet);
    dc.SelectObject(&styloReflet);
    dc.Ellipse(&reflet);

    dc.SelectObject(ancienPinceau);         // toujours remettre les anciens objets
    dc.SelectObject(ancienStylo);
}
