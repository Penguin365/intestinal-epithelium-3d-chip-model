# intestinal-epithelium-3d-chip-model
A 3D Chaste agent-based model of intestinal epithelial morphogenesis under chip-inspired confinement, released as part of a PhD thesis

# 3D Intestinal Epithelium Chip-Inspired Model

This repository contains the core code for a 3D agent-based model of intestinal epithelial morphogenesis in a chip-inspired domain. The model was developed as part of my PhD thesis to study how local cell rules and mechanical interactions can generate villus-like epithelial organisation without prescribing the final tissue shape.

The implementation is based on [Chaste](https://www.cs.ox.ac.uk/chaste/) and uses a node-based multicellular modelling framework.

## Thesis context

This repository supports the 3D modelling work presented in my PhD thesis. The model extends the regulatory ideas developed in the 2D framework and adds 3D mechanisms needed for epithelial morphogenesis.

The model includes algorithms and rules for:

- confined chip-like simulation geometry
- epithelial cell proliferation and cell-type assignment
- target-proportion-based soft and hard cell populations
- cell-type-dependent mechanical stiffness
- contact inhibition
- cell polarity mechanisms
- boundary interactions
- 3D epithelial structure formation and homeostasis

## Repository contents

This repository is being prepared for public release. It will contain the core source files needed to run the 3D model and a compact demonstration test.

Planned demo test:

- `test3Ddemo`

## Requirements

- Chaste
- CMake/SCons setup compatible with Chaste projects
- C++ compiler supported by Chaste

## References

- Pitt-Francis et al. (2009). Chaste: a test-driven approach to software development for biological modelling. *Computer Physics Communications*, 180(12), 2452–2471. https://doi.org/10.1016/j.cpc.2009.07.019
- Mirams et al. (2013). Chaste: an open source C++ library for computational physiology and biology. *PLoS Computational Biology*, 9(3), e1002970. https://doi.org/10.1371/journal.pcbi.1002970
- Langlands et al. (2016). Paneth Cell-Rich Regions Separated by a Cluster of Lgr5+ Cells Initiate Crypt Fission in the Intestinal Stem Cell Niche. *PLoS Biology*, 14(6), e1002491. https://doi.org/10.1371/journal.pbio.1002491
- Almet et al. (2018). A multicellular model of intestinal crypt buckling and fission. *Bulletin of Mathematical Biology*, 80(2), 335–359. https://doi.org/10.1007/s11538-017-0377-z
- Germann et al. (2019). ya\|\|a: GPU-Powered Spheroid Models for Mesenchyme and Epithelium. *Cell Systems*, 8(3), 261–266. https://doi.org/10.1016/j.cels.2019.02.007
- Montes Olivas (2022). Mathematical and computational modelling of intestinal organoids. PhD thesis, University of Bristol.

## Citation

If you use this code, please cite the associated PhD thesis and the Chaste software.

## License

This project is released under the BSD 3-Clause License.
