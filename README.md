# Számítógépes Grafika első házi feladat

Ez egy C++ és OpenGL nyelven íródott, interaktív 2D-s geometriai program, ami egyetemi tárgyam házi feladatként készült. A szoftver segítségével pontokat és egyeneseket lehet lehelyezni, mozgatni és a vonalak metszéspontjai helyére újabb pontokat tenni. Emellett kiírja az egyenes egyenletét is a konzolra.

## Főbb funkciók

A program egy egyszerű billentyűzet-vezérelt állapotgéppel működik, a funkciók között az alábbi gombokkal lehet váltani:  

**Pontok lehelyezése (p gomb):** Az egér bal gombjával kattintva piros pontokat rakhatunk le a képernyőre.  
![alt text](image.png)

**Vonalak rajzolása (l gomb):** Két már meglévő pontot egymás után kijelölve egy egyenest húzhatunk közöttük. A program a vonalat automatikusan meghosszabbítja a képernyő széleiig.  
![alt text](image-1.png)

**Vonalak mozgatása (m gomb):** Egy kijelölt vonalat az egérrel megfogva (drag-and-drop) valós időben elmozdíthatunk a felületen.  
![alt text](image-2.png)

**Metszéspontok számítása (i gomb):** Két tetszőleges egyenest kijelölve a program kiszámolja a találkozási pontjukat, és ha az a képernyőn belül van, automatikusan létrehoz oda egy új pontot.
![alt text](image-3.png)
