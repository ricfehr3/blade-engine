#!/usr/bin/env bash

outdir="${1}"

rm ../../games/gallery/graphics
ln -srf ./assets/buttons/* "${outdir}"
ln -srf ./assets/intro/* "${outdir}"
ln -srf ./assets/intro/* "${outdir}"
ln -srf "${outdir}" ../../games/gallery/graphics
ln -srf "${outdir}"/image_assets.h ../../games/gallery
ln -srf "${outdir}"/image_pairs.h ../../games/gallery
ln -srf "${outdir}"/../theme_a.png ../../games/gallery/graphics
ln -srf "${outdir}"/../theme_b.png ../../games/gallery/graphics
ln -srf "${outdir}"/../theme_c.png ../../games/gallery/graphics
