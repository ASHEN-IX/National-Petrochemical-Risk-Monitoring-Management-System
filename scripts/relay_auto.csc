getid myID
set next_hop 0
set is_configured 0

loop
    wait
    read packet
    if (packet != "")
        atget packet 0 prefix ":"
        
	cprint "Relay reçu:" packet
	
        if (prefix == "DISCOVERY")
            if (is_configured == 0)
                atget packet 1 sender_id ":"
                set next_hop sender_id
                set is_configured 1
                mark 1
                cprint "RELAY " + myID + " configuré, next_hop = " + next_hop
                send packet *       // Propagation DISCOVERY
                delay 500
                mark 0
            end
        else
            if (is_configured == 1)
                mark 1
                send packet next_hop   // Propagation ALERTE
                delay 200
                mark 0
            end
        end
    end

