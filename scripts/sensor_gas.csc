set rootid 13
atget id id
set threshold 380

loop
    areadsensor v
    if (v != "X")
        rdata v a b c
        print "Capteur " id ", Valeur = " c
        if (c > threshold)
            mark 1
            delay 200
            mark 0
            delay 200
            mark 1
            data alerte id c
            send alerte rootid
            print "Capteur " id " !!! ALERT !!! value = " c " --> SINK " rootid
            cprint "Capteur " id " !!! ALERT !!! value = " c " --> SINK " rootid
        end
    end
    delay 500

