# Sommario

- [Cos’è NFKC?](#cosè-nfkc)
- [Esempio equivalente in Python](#esempio-equivalente-in-python)
- [Come funziona il nostro esempio in C?](#come-funziona-il-nostro-esempio-in-c)
- [Il problema dei "Gemelli Diversi"](#1-il-problema-dei-gemelli-diversi)
- [Perché proprio NFKC? (La "K" fa la differenza)](#2-perché-proprio-nfkc-la-k-fa-la-differenza)
- [Cosa succederebbe senza NFKC?](#3-cosa-succederebbe-senza-nfkc)
- [Curiosità tecnica](#curiosità-tecnica)
- [Approccio matematico](#approccio-matematico)
# Algoritmo NFKC

## Cos’è NFKC?

Il nome tecnico: **NFKC**  
NFKC non è la "base" dell'intelligenza artificiale, ma è il portiere all'ingresso. Se l'IA fosse un grande ristorante di lusso, NFKC sarebbe la persona che lava e pela le verdure prima che lo chef inizi a cucinare.

Nello specifico, la maggior parte degli LLM moderni (come Llama o GPT) utilizza una versione chiamata NFKC (Normalization Form Compatibility Composition).


### Perché si usa?

In Unicode (lo standard dei caratteri), la stessa lettera può essere scritta in modi diversi che "visivamente" sono uguali ma "matematicamente" sono diversi.

**Esempio:**  
La "è" può essere un singolo carattere (U+00E8) oppure la combinazione di una "e" + un accento grave (U+0065 + U+0300).

Se non normalizzi, il tuo programma in C vedrebbe due cose diverse e il Tokenizer impazzirebbe.

Immagina Unicode come un gigantesco dizionario universale che assegna un numero a ogni lettera di ogni lingua esistente. Il problema è che, essendo enorme, è diventato un po' caotico.

---

## 1. Il problema dei "Gemelli Diversi"

In Unicode, puoi scrivere la stessa identica cosa in modi che il computer vede come diversi.

- **NFC (Composition):** Usa un carattere unico "precomposto" (es. è).
- **NFD (Decomposition):** Usa due pezzi separati (es. e + `).

Se scrivi "caffè" in un modo e io nell'altro, per un computer senza normalizzazione sono due parole diverse.  
Un LLM, che "legge" trasformando il testo in numeri (token), finirebbe per sprecare memoria ed energia cercando di imparare che "caffè-tipo-A" e "caffè-tipo-B" significano la stessa cosa.

---

## 2. Perché proprio NFKC? (La "K" fa la differenza)

Esistono varie forme di normalizzazione (NFC, NFD, NFKC, NFKD).  
Gli LLM preferiscono NFKC perché è la più "aggressiva" e semplifica la vita al modello.

La **K** sta per Compatibility (Compatibilità).  
Ecco cosa fa oltre a sistemare gli accenti:

- **Simboli matematici:**  
  Se scrivi $2^5$ usando il carattere speciale "5 esponente" (⁵), NFKC lo trasforma in un normale "5".
- **Frazioni:**  
  La frazione precomposta "½" viene trasformata in "1/2".
- **Stili estetici:**  
  Se scrivi in quel font strano dei social tipo 𝖄𝖔𝖚𝖙𝖚𝖇𝖊, NFKC lo riporta a un normale "Youtube".

**Altri esempi:**
- "Ⅷ" (numero romano otto) → "VIII"
- "①" (cerchiato) → "1"
- "ℌello" (simbolo matematico) → "Hello"

---

## 3. Cosa succederebbe senza NFKC?

Senza questa pulizia, il Tokenizer (il componente che spezzetta le parole per l'IA) impazzirebbe.

| Testo Originale         | Senza NFKC (Token) | Con NFKC (Token) |
|-------------------------|--------------------|------------------|
| caffè (NFC)             | [342]              | [501]            |
| caffe + ◌̀ (NFD)        | [201, 88]          | [501]            |
| ℌello (Simbolo)         | [994, 12, 45]      | [501]            |

In breve:  
Senza NFKC, l'IA dovrebbe essere 10 volte più grande solo per capire che "caffè" scritto in modi diversi è sempre la stessa bevanda.  
Normalizzando, riduciamo il rumore e rendiamo l'IA più intelligente e veloce.

---

## Curiosità tecnica

NFKC non è perfetta: a volte "perde" informazioni.  
Ad esempio, trasforma $2^5$ in $25$, il che potrebbe sembrare un errore.  
Per questo i programmatori devono stare attenti a quando applicarla!

---

## Approccio matematico

Per capire bene la normalizzazione Unicode (e NFKC) dobbiamo passare dal concetto di "testo" a quello di insiemi matematici e funzioni di trasformazione.

La matematica alla base non è fatta di calcoli (come addizioni o integrali), ma di Logica, Teoria degli Insiemi e Algebra Astratta.

### 1. Il concetto di Relazione di Equivalenza

In matematica, due oggetti diversi possono essere considerati "lo stesso" all'interno di un certo contesto.

**Esempio:**  
In aritmetica modulare (quella dell'orologio), il numero 14 e il numero 2 sono "lo stesso" (entrambi indicano le due del pomeriggio).

In Unicode, abbiamo due tipi di equivalenza:

- **Equivalenza Canonica ($\\cong$):**  
  Due sequenze di caratteri sono identiche nell'aspetto e nel significato.  
  Esempio: e + ◌̀ (accento) $\\cong$ è (carattere unico).

- **Equivalenza di Compatibilità ($\\approx$):**  
  Due sequenze hanno lo stesso significato semantico ma aspetto diverso.  
  Esempio: ⁵ (esponente) $\\approx$ 5 (numero normale).

NFKC è una funzione che prende tutti gli elementi che appartengono alla stessa "classe di equivalenza" e li mappa su un unico rappresentante canonico.

---


## Esempio Python

### 1. La tabella delle sostituzioni

Invece di una struct, usiamo una lista di coppie (tupla): ogni coppia dice "se trovi questo simbolo, sostituiscilo con quest’altro".

```python
maps = [
  ("½", "1/2"),
  ("⁵", "5"),
  ("Ⅷ", "VIII"),
  ("è", "e`"),
  ("ℌ", "H"),
]
```

### 2. La funzione di normalizzazione

La funzione prende una frase e, per ogni regola nella tabella, sostituisce il simbolo strano con quello normale:

```python
def normalize_nfkc(text):
  for src, dst in maps:
    text = text.replace(src, dst)
  return text
```

### 3. Esempi pratici

Ecco come funziona con alcune frasi:

```python
examples = [
  "caffè",
  "Ho mangiato ½ mela",
  "Potenza: 2⁵",
  "Simbolo: ℌello",
  "Romano: Ⅷ",
]

for example in examples:
  normalized = normalize_nfkc(example)
  print(f"Originale : {example}")
  print(f"Normalizzato: {normalized}\n")
```

### 4. Perché è ancora più facile?

In Python non servono puntatori o struct: le stringhe e le liste fanno già tutto il lavoro "magico" per noi. Così il codice è più corto e facile da leggere, ma il concetto è lo stesso!

## Come funziona il nostro esempio in C?

Per spiegare la normalizzazione, abbiamo scritto un piccolo programma in C. Ecco i concetti chiave spiegati:

### 1. La tabella delle sostituzioni

Abbiamo creato una piccola "tabella" (un array di struct Map) dove scriviamo tutte le regole di sostituzione che vogliamo insegnare al programma.
Naturalmente, le grosse aziende che hanno letto tutta wikipedia e milioni di libri, siti e documenti, hanno delle mappe immense.

> **Nota:** Nel nostro esempio la tabella è piccola per semplicità didattica, ma nella realtà le aziende che addestrano IA su testi di tutto il mondo usano database di mapping enormi, che coprono praticamente ogni carattere Unicode esistente. Questo permette di normalizzare testi provenienti da qualsiasi lingua o fonte, proprio come fanno i grandi modelli linguistici.
Ad esempio:

```c
static Map maps[] = {
  {"\xC2\xBD", "1/2"},     // ½
  {"\xE2\x81\xB5", "5"},   // ⁵
  {NULL, NULL}
};
```

### 4. L’algoritmo passo-passo

1. Prende una lettera (o simbolo) alla volta dalla frase.
2. Controlla se quella lettera è nella tabella delle sostituzioni.
3. Se la trova, la sostituisce con la versione "normale".
4. Se non la trova, la copia così com’è.
5. Continua fino alla fine della frase.

Così, anche se qualcuno scrive "Ho mangiato ½ mela", il programma trasforma tutto in "Ho mangiato 1/2 mela".

### 5. Perché è utile?

Questo esempio è molto semplice, ma mostra come si può "insegnare" a un computer a riconoscere e sistemare simboli strani, proprio come fa NFKC per le intelligenze artificiali vere!

