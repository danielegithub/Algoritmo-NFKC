# Esempio didattico di normalizzazione "NFKC" in Python
# Questo script mostra come sostituire simboli "strani" con versioni "normali"
# usando una tabella di mapping, proprio come nel C.

# 1. La tabella delle sostituzioni (lista di tuple)
maps = [
    ("½", "1/2"),      # frazione
    ("⁵", "5"),        # esponente
    ("Ⅷ", "VIII"),     # numero romano
    ("è", "e`"),       # esempio accento
    ("ℌ", "H"),        # simbolo matematico
]

# 2. La funzione di normalizzazione
def normalize_nfkc(text):
    for src, dst in maps:
        text = text.replace(src, dst)
    return text

# 3. Esempi di utilizzo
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
