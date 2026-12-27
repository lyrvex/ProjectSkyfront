"""Download CC0 source maps into the ignored build directory."""
from pathlib import Path
from urllib.request import Request, urlopen
import json
import hashlib

out=Path(__file__).resolve().parents[1]/'Builds/Ground'
out.mkdir(parents=True,exist_ok=True)
def get(url):
    with urlopen(Request(url,headers={'User-Agent':'Project Skyfront terrain development'}),timeout=60) as res:
        return res.read()

for name in ('aerial_asphalt_01','leafy_grass','aerial_grass_rock','clean_asphalt','sparse_grass'):
    info=json.loads(get('https://api.polyhaven.com/files/'+name))
    for channel in (('Diffuse','nor_dx') if name in ('leafy_grass','clean_asphalt') else ('Diffuse',)):
        src=info[channel]['4k']['jpg']
        path=out/(name+'_'+channel+'.jpg')
        assert src['url'].startswith('https://dl.polyhaven.org/file/ph-assets/')
        data=path.read_bytes() if path.exists() else get(src['url'])
        assert hashlib.md5(data).hexdigest()==src['md5']
        path.write_bytes(data)
        print(path.name,flush=True)
