# Notes on performance


## currently 150/min 
### reasons
    - could be due to short-time out as it leads to wasting time waiting on a  server and only getting half the document before
        dropping the connection and that document never gets added to the whole count 
    - but a long time out leads to use waiting on slow connections before 
    - building with no relase version
### possible fixes
    - make a long timeout but dont wait on all connections before filling up the local q
    - currently tesitng 

    

### current testing
    - testing both with 1.5 timeout (main and multi)

    - 1st run (multi):
    
                batch: docs=15 download=1.50396s parse=0.0586841s
                batch: docs=121 download=28.0642s parse=0.586175s
                batch: docs=28 download=4.53328s parse=0.32648s
                batch: docs=87 download=62.5295s parse=0.176281s
                batch: docs=0 download=10.0291s parse=4.1e-08s

first i will add an 1500 ms delay here

