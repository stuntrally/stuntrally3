#!/usr/bin/python3
#!/usr/bin/env python3
import sys
import os
from PIL import Image
import PIL


#  Quick tool to crop screeshots from 1920x1080 to 1024x1024 for vehicle previews.
#  Info how to make them in cameras.xml at end.

#  params  -----
#  e.g. put screenshot files into _previews2 dir, it will crop them to _previews dir
dir = os.getcwd()
dirTo   = dir + '/_previews'
dirFrom = dirTo + '2'

percent = 95   # save jpg %
size = 1024
left = 448
top = 28
#---------------
right = left + size
bottom = top + size

cnt = 0
#os.chdir(dirFrom)


#  Main loop
#------------------------------------------------------------------------------------------
files = os.listdir(dirFrom)
print(files)

for fname in files:
	fpath = os.path.join(dirFrom, fname)
	if os.path.isfile(fpath):

		fspl = os.path.splitext(fname)
		fne = fspl[0]  # fname no ext
		ext = str.lower(fspl[1][1:])

		if True: #ext == 'jpg':
			cnt += 1
			print('------- ' + str(cnt) + ' ---  ' + fname)

			img = Image.open(fpath)
			#fname = name[0] + '.jpg'
			fnew = os.path.join(dirTo, fne + '.jpg')  # new filename
			print(fnew)
			inew = img.crop((left, top, right, bottom))
			inew.save(fnew, quality=percent)

#  stats
print('---- End')
print('All: ' + str(cnt))
