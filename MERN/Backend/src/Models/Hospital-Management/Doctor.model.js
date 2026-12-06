import mongoose from "mongoose"

const doctorSchema = new mongoose.Schema(
  {
    name: {
        type: String,
        required: true
    },
    salary: {
        type: String,
        required: true
    },
    qualification: {
        type: String,
        required: true
    },
    specialization: {
        type: String,   
        required: true
    },
    experience: {
        type: String,
        required: true
    },
    contact: {
        type: String,
        required: true
    },
    WorksInHospital: {
        type: mongoose.Schema.Types.ObjectId,
        ref: "Hospital",
        required: true
    }
}, { timestamps: true })

export default mongoose.model("Doctor", doctorSchema)