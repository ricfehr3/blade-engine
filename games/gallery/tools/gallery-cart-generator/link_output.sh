#!/usr/bin/env bash

outdir="${1}"
galdir="../../"
graphdir="../../graphics"

rm "${graphdir}"
ln -srf ./assets/buttons/* "${outdir}"
ln -srf ./assets/intro/* "${outdir}"
ln -srf ./assets/intro/* "${outdir}"
ln -srf "${outdir}" "${graphdir}"
ln -srf "${outdir}"/image_assets.h "${galdir}"
ln -srf "${outdir}"/image_pairs.h "${galdir}"
ln -srf "${outdir}"/../theme_a.png "${graphdir}"
ln -srf "${outdir}"/../theme_b.png "${graphdir}"
ln -srf "${outdir}"/../theme_c.png "${graphdir}"
