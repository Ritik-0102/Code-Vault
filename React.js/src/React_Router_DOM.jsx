import {Routes,Route} from 'react-router-dom'
import Navbar from './Components/Navbar'
import Home from './Pages/Home'
import About from './Pages/About'
import Contact from './Pages/Contact'

// To use React Router DOM, we need to install it first using the following command:
// npm install react-router-dom
// And then we need to Enclose the App component with BrowserRouter in main.jsx file.

// Main.jsx file:

// import { BrowserRouter } from 'react-router-dom'
// createRoot(document.getElementById('root')).render(
//   <BrowserRouter>
//     <App />
//   </BrowserRouter>
// )

const React_Router_DOM = () => {
  return (
    <div style={{backgroundColor:'chocolate' , color:'white', height:'500px'}}>
        <h1>React Router DOM</h1>

        <Navbar />

        <Routes>
            <Route path='/' element={<Home />} />
            <Route path='/about' element={<About />} />
            <Route path='/contact' element={<Contact />} />
        </Routes>
    </div>
  )
}

export default React_Router_DOM
