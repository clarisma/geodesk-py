from geodesk import *

world = Features("d:\\geodesk\\tests\\ww2")

m=Map()
for lat in range(-85,85,1):
    for lon in range(-180,180,1):
       m.add(lonlat(lon,lat), tooltip=f"{lon},{lat}")
m.show()

