import {useEffect, useState} from 'react'
import './Gallery_App.css'

const Gallery_App = () => {

  const [Images, setImages] = useState([])
  const [PageNo, setPageNo] = useState(2);
  const [Loading, setLoading] = useState(false);

  const getData = async () => {
    setLoading(true)
    const response = await fetch(`https://picsum.photos/v2/list?page=${PageNo}&limit=10`)
    setImages(await response.json())
    setLoading(false)
  }

  useEffect(() => {
    getData();
  },[PageNo])



  return (
    <div className='GalleryApp'>
      <h1>Gallery App</h1>

      <div className='Gallery'>
        {Loading ? (
          <p className = 'loader'>Loading...</p>
        ) : (
          Images.map(function(elem,idx){
            return <div key = {idx}>
              <img src={elem.download_url}></img>
              <p>{elem.author}</p>
            </div>
          })
        )}
      </div>

      <button
        disabled = {PageNo === 2}
        onClick={() => {
          setImages([])
          setPageNo(PageNo - 1)
        }}> Prev </button>

      <p>Page {PageNo - 1}</p>

      <button onClick={() =>{
        setImages([])
        setPageNo(PageNo + 1)
      }}> Next </button>
    </div>
  )
}

export default Gallery_App
