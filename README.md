# THE AMAZING DIGITAL CIRCUS — 8-Bit Chronicles (C++20 / SDL2)

Un RPG natif en **C++20 + SDL2** inspiré de *The Amazing Digital Circus*, des animations 8-bit de **Gatekid3**, et du système de combat Trio de *Deltarune* (**Kristal**).

## Fonctionnalités (Chapitre 1 : « La Faille du Chapiteau »)
- **4 zones connectées (HD-2D)** : Chapiteau Principal, Couloir des Chambres (énigme des 3 dalles), Antre des Gloinks, Faille de Kaufmo Abstrait.
- **Équipe Trio Deltarune** : Pomni + Jax + Ragatha par défaut, échange libre avec Kinger, Gangle et Zooble au Chapiteau (`[T]`).
- **3 Boss uniques** : Reine Gloink (Mini-Boss), Kaufmo Abstrait (Boss Final avec effets de glitch chromatique), et Caine (Boss Secret).
- **Combat Trio** : 3 cartes UI, jauge TP (0–100%), anneau de Graze, barre de timing critique, compétences uniques et option Pacifiste (`EPARGNER`).
- **Audio chiptune temps réel** : synthétiseur SDL2 multi-voix intégré (5 pistes + SFX).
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
