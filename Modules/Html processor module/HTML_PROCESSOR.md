# html_processor

C modulis, kuris leidžia iš programos pakeisti dalį HTML failo,
neliečiant likusio puslapio. Puslapį rašote paprastu HTML, o modulis
keičia tik tas vietas, kurias pažymite.

Failai: `html_processor.h`, `html_processor.c`.

## Kaip pažymėti vietą

Apgaubkite tekstą HTML komentarų pora. Vardą sugalvojate patys.

```html
<h1><!--Name_start-->Liudvikas<!--Name_end-->'s fitness plan</h1>
<p>Age: <!--Age_start-->19<!--Age_end--> years</p>
```

Naršyklė komentarų nerodo, tad puslapis atrodo įprastai. Po pakeitimo
žymekliai lieka vietoje, todėl programą galima leisti dar kartą, ir ji
pakeis tas pačias vietas.

## Funkcijos

| Funkcija | Ką daro |
|---|---|
| `get_file(fileName, mode)` | Atidaro failą. Jei nepavyksta, grąžina `NULL`. Skaitymui naudokite `"rb"`. |
| `get_file_content(fileHandle, &content)` | Nuskaito visą failą į vieną eilutę atmintyje. Grąžina failo dydį arba `-1`. |
| `search_markers(content, marker, &start, &end)` | Randa `<!--marker_start-->` ir `<!--marker_end-->`. `start` rodo iškart po pradžios žymekliu, `end` į pabaigos žymeklio pradžią. |
| `replace_section(&content, marker, newContent)` | Pakeičia tekstą tarp žymeklių nauju tekstu. |
| `get_section(&content, marker, &newContent)` | Nukopijuoja tekstą tarp žymeklių į naują eilutę. Patogu, kai HTML gabalai (šablonai) laikomi atskirame faile. |

`search_markers`, `replace_section` ir `get_section` grąžina `1`, jei
pavyko, ir `-1`, jei ne. Jei žymeklis nerastas, atspausdinamas jo vardas.

## Pavyzdys

```c
#include <stdio.h>
#include <stdlib.h>
#include "html_processor.h"

int main(void)
{
    FILE *fileHandle = get_file("index.html", "rb");
    if (fileHandle == NULL) return -1;

    char *content = NULL;
    long fileSize = get_file_content(fileHandle, &content);
    fclose(fileHandle);
    if (fileSize == -1 || content == NULL) return -1;

    /* Skaicius pirma paverciame tekstu */
    char buffer[32];
    snprintf(buffer, sizeof buffer, "%u", 21u);

    if (replace_section(&content, "Name", "Tomas") != 1 ||
        replace_section(&content, "Age", buffer) != 1) {
        free(content);
        return -1;
    }

    /* Rezultata irasome i nauja faila */
    FILE *outputHandle = fopen("output.html", "w");
    if (outputHandle == NULL) {
        free(content);
        return -1;
    }
    fprintf(outputHandle, "%s", content);
    fclose(outputHandle);

    free(content);
    return 0;
}
```

Kompiliuojant nurodykite abu `.c` failus (`.c` failo neinclude'inkite):

```
gcc -Wall -Wextra -o programa main.c html_processor.c
```

## Ką verta žinoti

- **Atmintis.** `get_file_content` ir `get_section` išskiria atmintį,
  tad rezultatą pabaigoje reikia atlaisvinti su `free()`.
  `replace_section` seną eilutę atlaisvina pati ir per `&content`
  grąžina naują.
- **Vardai turi būti unikalūs.** Jei tas pats žymeklis faile yra du
  kartus, keičiamas tik pirmasis.
- **Specialūs simboliai.** Tekstas įstatomas toks, koks yra. Jei jame
  gali būti `<`, `>` ar `&`, pirma pakeiskite juos į `&lt;`, `&gt;`,
  `&amp;`.
- **Windows.** Failus skaitykite su `"rb"`, kad sutaptų failo dydis.

## Autoriai

Workout Planner komanda (BerniukaiSaldainiukai), VU MIF, Procedūrinis
programavimas, 2026.
