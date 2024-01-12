<br />
<div align="center">
  <a href="https://github.com/github_username/repo_name">
    <img src="https://fr.yohan.world/wp-content/uploads/sites/2/2019/05/42sh.jpg" alt="42sh" height="100">
  </a>

<h3 align="center">42sh</h3>

  <p align="center">
Un interpréteur de commande Unix (shell) compatible POSIX.
  </p>
</div>



<details>
  <summary>Voir les catégories</summary>
  <ol>
    <li>
      <a href="#a-propos">À propos</a>
      <ul>
        <li><a href="#outils-utilisés">Outils utilisés</a></li>
      </ul>
    </li>
    <li>
      <a href="#comment-utiliser-notre-42sh-?">Comment utiliser notre 42sh ?</a>
      <ul>
        <li><a href="#conditions-préalables">Conditions Préalables</a></li>
        <li><a href="#générer-le-binaire">Générer le binaire</a></li>
      </ul>
    </li>
    <li><a href="#usage">Usage</a></li>
    <li><a href="#roadmap">Roadmap</a></li>
    <li><a href="#auteurs">Auteurs</a></li>
  </ol>
</details>

## À propos

Le projet Shell 42sh est un projet de 4 semaines (à réaliser en groupe) qui est constitue une synthèse de la période C/UNIX. Il a pour but de programmer un interpréteur de commande Unix (shell). La finalité de ce projet est d’améliorer les compétences dans le système UNIX, le langage C et ses paradigmes de programmation.

Ce projet est une démonstration du savoir-faire professionnel en programmation acquis pendant le semestre.

### Outils utilisés

* ![C](https://img.shields.io/badge/c-%2300599C.svg?style=for-the-badge&logo=c&logoColor=white)
* ![Shell Script](https://img.shields.io/badge/shell_script-%23121011.svg?style=for-the-badge&logo=gnu-bash&logoColor=white)
* ![Git](https://img.shields.io/badge/git-%23F05033.svg?style=for-the-badge&logo=git&logoColor=white)
* ![GitLab CI](https://img.shields.io/badge/gitlab%20ci-%23181717.svg?style=for-the-badge&logo=gitlab&logoColor=white)
* ![Neovim](https://img.shields.io/badge/NeoVim-%2357A143.svg?&style=for-the-badge&logo=neovim&logoColor=white)
* ![NixOS](https://img.shields.io/badge/NIXOS-5277C3.svg?style=for-the-badge&logo=NixOS&logoColor=white)

## Comment utiliser notre 42sh ?

### Conditions préalables

```sh
apt-get install autoconf gcc
```

### Générer le binaire

```sh
git clone https://gitlab.cri.epita.fr/louis.romain/42sh
autoreconf --install
./configure
make -C src
```

Le binaire 42sh se trouve dans le dossier `src`

## Usage

* Lancer 42sh en lecture sur l'entrée standard
    ```sh
    ./42sh
    ```
* Lancer 42sh à l'aide d'une chaîne de caractères
    ```sh
    ./42sh -c <msg>
    ```
* Lancer 42sh à l'aide d'un fichier
    ```sh
    ./42sh <file>
    ```

_Pour plus d'informations, voir la [Documentation]()_

## Roadmap

- [ ] STEP 1
    - [x] Simple Lexer
    - [x] Simple parser
    - [x] Simple AST
    - [x] IO Backend
    - [x] Testsuite
    - [x] Gitlab CI
    - [] If node
    - [] Compound list
- [ ] STEP 2
- [ ] STEP 3
- [ ] STEP 4

<!-- Auteurs -->
## Auteurs

* Pierre-Louis IPPOLITI - `pierre-louis.ippoliti`
* Guillaume RODRIGUEZ - `guillaume.rodriguez`
* Louis ROMAIN - `louis.romain`
* Camile SKALLI - `camile.skalli`
