getid myID
set myID 13
mark 1
cprint "SERVER LORA ACTIF"

delay 1000
msg_disc = "DISCOVERY:" + myID
send msg_disc *          // envoyer DISCOVERY pour configurer relay/gateway

loop
    wait
    read packet
    if (packet != "")
        atget packet 1 type ":"
        if (type == "ALERTE")
            mark 1
            cprint "LORA RECU : " + packet
            delay 500
            mark 0
        end
    end

