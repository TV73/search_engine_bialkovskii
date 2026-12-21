# Строит тестовый индекс data/index из data/pets.json (правило из п. 10.3)
import json
import os
import re

import faiss
import numpy as np


def tokenize(text):
    return re.findall(r"[a-z0-9]+", text.lower().replace("'", ""))


def embed(tokens):
    vector = np.zeros(512)
    for token in tokens:
        bounded = "<" + token + ">"
        features = ["w:" + token]
        features += ["g:" + bounded[i:i + 3] for i in range(len(bounded) - 2)]
        for feature in features:
            h = 0xcbf29ce484222325
            for byte in feature.encode():
                h = ((h ^ byte) * 0x100000001b3) % 2**64
            vector[h % 512] += -1 if h >> 63 else 1
    norm = np.linalg.norm(vector)
    return (vector / norm if norm else vector).astype("float32")


with open("data/pets.json") as f:
    documents = json.load(f)
for number, document in enumerate(documents):
    document["id"] = number + 10
    document["file"] = "pets.json"

index = faiss.IndexIDMap(faiss.IndexFlatIP(512))
index.add_with_ids(
    np.stack([embed(tokenize(d["content"])) for d in documents]),
    np.array([d["id"] for d in documents], dtype="int64"),
)

os.makedirs("data/index", exist_ok=True)
faiss.write_index(index, "data/index/index.faiss")
with open("data/index/documents.json", "w") as f:
    json.dump(documents, f, indent=2)

query = embed(["cat", "milk"])
for d in documents:
    print(d["title"], "%.4f" % float(query @ embed(tokenize(d["content"]))))
