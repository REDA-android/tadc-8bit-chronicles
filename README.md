# THE AMAZING DIGITAL CIRCUS — 8-Bit Chronicles (C++20 / SDL2)

Un RPG natif en **C++20 + SDL2** inspiré de *The Amazing Digital Circus*, des animations 8-bit de **Gatekid3**, et du système de combat Trio de *Deltarune* (**Kristal**).

## Fonctionnalités
- **Chapitre 1 : « La Faille du Chapiteau »** — 4 zones connectées (Chapiteau Principal, Couloir des Chambres, Antre des Gloinks, Faille de Kaufmo Abstrait) + 3 boss (**Reine Gloink**, **Kaufmo Abstrait**, **Caine**).
- **Chapitre 2 : « Le Royaume de Bonbons »** — Zone Canyon du Sirop (portail ouest du Chapiteau) avec **Princesse Loolilalu**, boss **Gummigoo** (musique Western-Candy dédiée), et **Gummigoo** jouable comme 7e héros (*Lasso Sirop*).
- **Chapitre 3 : « Le Manoir de Mildenhall »** — Zone Manoir hanté (portail sud du Chapiteau) avec **Kinger Lucide**, candélabres lumineux HD-2D, et boss spectral **Baron Mildenhall** (musique baroque horreur `ManorBoss`).
- **Équipe Trio Deltarune** : Pomni + Jax + Ragatha par défaut, échange libre avec Kinger, Gangle, Zooble et Gummigoo au Chapiteau (`[T]`).
- **Combat Trio** : 3 cartes UI, jauge TP (0–100%), anneau de Graze, barre de timing critique, compétences uniques et option Pacifiste (`EPARGNER`).
- **Audio chiptune temps réel** : synthétiseur SDL2 multi-voix intégré (7 pistes + SFX).
- **Sauvegarde locale JSON** (`savegame.json`).

## Compilation & Lancement (Linux / Ubuntu)
```bash
sudo apt-get install -y g++ cmake libsdl2-dev
cmake -S . -B build
cmake --build build -j$(nproc)
./build/tadc_rpg
```

## Tests automatisés & Captures headless
```bash
./build/tadc_rpg --selftest
xvfb-run -a ./build/tadc_rpg --capture ./screenshots
```
