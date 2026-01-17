# PCC - semestrální úloha

## Kód
* Obsahuje váš kód CMakeLists.txt přes který se vaše semestrálka dá postavit?
  * ANO
* Je implementována nápověda (argument programu --help)?
  * ANO
## Použití vláken pro vyšší bodové hodnocení
* Používá váš kód alespoň tři vlákna, která správně komunikují?
  * ANO
* Nepoužívá váš kód rozšíření jazyka? (Například OpenMP, VLA)
  * ANO
* Nepoužívá váš kód nepřenosné knihovny (Například POSIX, Win32, filesystem, windows.h, conio.h)
  * ANO
## Testování
* Obsahuje vaše řešení popis způsobů a postupů testování? Obsahuje příklady testů, které jste prováděli?
  * testovací scénáře:
    * hard q
    * hard 1 q
    * hard 1 2 q
    * hard 1 3 1 2 3 2 1 3 2 1 2 3 1 3
    * hard 1 3 1 2 u 1 2 3 2 1 3 2 1 2 3 1 3
* Zkontrolovali jste svoje řešení s využitím vhodného analytického nástroje (valgrind, dr. Memory apod.)?
  * ano řešení jsme zkontroloval přes valgrind
  * ![img.png](img.png)
## Zpráva
* Obsahuje vaše zpráva hash commitu (nebo tag), vůči kterému byla napsaná?
  * nevim co přesně znamená
* Obsahuje vaše zpráva popis zadání?
  * zadání:
    * implementoval jsem hru Hanojské věže
* Obsahuje vaše zpráva popis ovládání hry?
  * ovládání:
    * hru ovládáme pomocí čísel
    * věž nejvíc na levo je '1'
    * vež na pravo od ní je '2' atd.
    * pokud chceme uprostřed hry ukončit hru tak zmáčkneme 'q'
    * pokud chceme vrátit tah tak zmáčkneme 'e'
* Obsahuje vaše zpráva popis možností a způsobů nastavení hry?
  * nastavení hry
    * pokud zapneme program, tak na začátku se to zeptá jestli chceme "easy" nebo "hard"
    * easy znamená, že tam budou 4 věže a hard budou jen 3 věže
* Máte proměnné a funkce programu řádně zdokumentovány? Jsou všude doplněny komentáře?
  * ANO


