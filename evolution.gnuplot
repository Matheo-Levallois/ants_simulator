set encoding utf8
set datafile commentschars "#"
set grid
set key outside

while (1) {
    clear
    set multiplot layout 2,1

    set title "Population de la colonie"
    unset xlabel
    set ylabel "Nombre de fourmis"
    plot "evolution.txt" using 1:2 with lines lw 2 title "Total", \
         "" using 1:3 with lines title "Reine", \
         "" using 1:4 with lines title "Ouvrieres", \
         "" using 1:5 with lines title "Eclaireuses", \
         "" using 1:6 with lines title "Soldats", \
         "" using 1:7 with lines title "Esclavagistes"

    set title "Nourriture"
    set ylabel "Unites de nourriture"
    set xlabel "Heures de simulation"
    plot "evolution.txt" using 1:8 with lines title "Stock de la colonie", \
         "" using 1:9 with lines title "Nourriture recoltee"

    unset multiplot
    pause 1
}
